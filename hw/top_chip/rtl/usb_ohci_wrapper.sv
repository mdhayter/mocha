// Copyright lowRISC and contributors (COSMIC project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0

`include "axi/typedef.svh"

// USB 1.1 host: SpinalHDL's UsbOhci (vendored from spinal-usb-ohci) on a TI TUSB1210 ULPI PHY,
// through a TUSB1210 serial-mode bridge in its host role (vendored as usb_ulpi_fs_serial).
//
// - Control: an AXI device of the rest-of-chip crossbar, converted to the controller's 32-bit
//   data and 12-bit address. Its ID width must match the controller's (6, a generator parameter).
// - DMA: an AXI host towards DRAM (top_chip_system's external DMA port). Writes carry user 0, so
//   the tag controller clears the tag of anything USB writes. Software keeps the controller's
//   data structures and buffers in DRAM.
// - The controller's bus side runs on clk_i. Its PHY side runs on the TUSB1210's 60 MHz ULPI
//   clock, which only runs once the PHY is out of reset, so that domain is held in reset until
//   the bridge has set the PHY up.
// - Port power drives the TUSB1210's CPEN (the board's VBUS switch, JP1 and JP2 closed) through
//   the bridge. Overcurrent is the switch's flag (VBUSOC, active low) or VBUS lost while powered,
//   which the bridge reports.
module usb_ohci_wrapper (
  // Bus clock and reset
  input  logic clk_i,
  input  logic rst_ni,

  // Control: AXI device
  input  top_pkg::axi_dev_req_t  axi_req_i,
  output top_pkg::axi_dev_resp_t axi_resp_o,

  // DMA: AXI host
  output top_pkg::axi_req_t  dma_req_o,
  input  top_pkg::axi_resp_t dma_resp_i,

  // Interrupt, synchronous to clk_i
  output logic irq_o,

  // TUSB1210 ULPI
  input  logic       ulpi_clk_i,
  output logic       ulpi_rst_no,
  inout  wire  [7:0] ulpi_data_io,
  input  logic       ulpi_dir_i,
  input  logic       ulpi_nxt_i,
  output logic       ulpi_stp_o,

  // VBUS switch overcurrent flag, active low, asynchronous
  input  logic usb_vbusoc_ni,

  // Bridge status, in the ULPI clock domain (see usb_ulpi_fs_serial)
  output logic [7:0] debug_o
);
  // The controller's control port: 32-bit data, 12-bit address, 6-bit ID.
  localparam int unsigned CtrlIdWidth   = 6;
  localparam int unsigned CtrlAddrWidth = 12;
  localparam int unsigned CtrlDataWidth = 32;

  if (top_pkg::AxiDevIdWidth != CtrlIdWidth) begin : gen_id_width_check
    $error("usb_ohci_wrapper: AxiDevIdWidth must match UsbOhciMocha's control ID width (6)");
  end

  ////////////////
  // ULPI clock //
  ////////////////

  // The PHY's ULPI_CLK arrives on a clock-capable pin; Vivado adds no global buffer for it.
  logic clk_ulpi;
  BUFG u_ulpi_clk_bufg (
    .I (ulpi_clk_i),
    .O (clk_ulpi)
  );

  ////////////
  // Bridge //
  ////////////

  logic [7:0] ulpi_data_in, ulpi_data_out, ulpi_data_oe;
  logic       usb_dp_write, usb_dm_write, usb_write_en, usb_dp_read, usb_dm_read;
  logic       usb_power, usb_overcurrent, usb_vbus_fault;
  logic [7:0] bridge_debug;

  usb_ulpi_fs_serial #(
    .Host             (1'b1),
    .DropTxEcho       (1'b1),    // the OHCI would decode its own transmit's echo
    .ResetRefCycles   (80),      // 1.6 us at 50 MHz
    .TimeoutRefCycles (100000)   // 2 ms at 50 MHz
  ) u_usb_ulpi_fs_serial (
    .clk_ref_i          (clk_i),
    .rst_ref_ni         (rst_ni),
    .en_i               (1'b1),
    .ulpi_clk_i         (clk_ulpi),
    .ulpi_rst_no        (ulpi_rst_no),
    .ulpi_data_i        (ulpi_data_in),
    .ulpi_data_o        (ulpi_data_out),
    .ulpi_data_oe_o     (ulpi_data_oe),
    .ulpi_dir_i         (ulpi_dir_i),
    .ulpi_nxt_i         (ulpi_nxt_i),
    .ulpi_stp_o         (ulpi_stp_o),
    .usb_dp_pullup_en_i (1'b0),
    .usb_vbus_power_i   (usb_power),
    .usb_tx_use_d_se0_i (1'b0),
    .usb_tx_d_i         (1'b0),
    .usb_tx_se0_i       (1'b0),
    .usb_dp_i           (usb_dp_write),
    .usb_dn_i           (usb_dm_write),
    .usb_tx_oe_i        (usb_write_en),
    .usb_rx_dp_o        (usb_dp_read),
    .usb_rx_dn_o        (usb_dm_read),
    .usb_rx_d_o         ( ),
    .usb_sense_o        ( ),
    .usb_vbus_fault_o   (usb_vbus_fault),
    .debug_o            (bridge_debug)
  );

  assign debug_o = bridge_debug;

  // ULPI DATA: each bit driven by the bridge or the PHY, as the bridge says.
  for (genvar i = 0; i < 8; i++) begin : gen_ulpi_data
    IOBUF u_ulpi_data_iobuf (
      .I  (ulpi_data_out[i]),
      .T  (!ulpi_data_oe[i]),
      .IO (ulpi_data_io[i]),
      .O  (ulpi_data_in[i])
    );
  end

  ///////////////////////////////////////
  // ULPI clock domain reset and inputs //
  ///////////////////////////////////////

  // The controller's PHY side comes out of reset once the bridge has set the PHY up
  // (debug_o[6]), and goes back into reset if the bridge loses it. Asserted asynchronously by
  // rst_ni.
  logic rst_phy_n;
  prim_flop_2sync #(
    .Width      (1),
    .ResetValue (1'b0)
  ) u_rst_phy_sync (
    .clk_i  (clk_ulpi),
    .rst_ni (rst_ni),
    .d_i    (bridge_debug[6]),
    .q_o    (rst_phy_n)
  );

  // Overcurrent, into the ULPI clock domain: the switch's flag (synchronised) or the bridge's
  // VBUS fault (already in that domain).
  logic vbusoc_sync_n;
  prim_flop_2sync #(
    .Width      (1),
    .ResetValue (1'b1)
  ) u_vbusoc_sync (
    .clk_i  (clk_ulpi),
    .rst_ni (rst_phy_n),
    .d_i    (usb_vbusoc_ni),
    .q_o    (vbusoc_sync_n)
  );
  assign usb_overcurrent = !vbusoc_sync_n || usb_vbus_fault;

  ////////////////////////////
  // Control port: 64 to 32 //
  ////////////////////////////

  typedef logic [CtrlDataWidth-1:0]   ctrl_data_t;
  typedef logic [CtrlDataWidth/8-1:0] ctrl_strb_t;
  `AXI_TYPEDEF_W_CHAN_T(ctrl_w_chan_t, ctrl_data_t, ctrl_strb_t, top_pkg::user_t)
  `AXI_TYPEDEF_R_CHAN_T(ctrl_r_chan_t, ctrl_data_t, top_pkg::id_dev_t, top_pkg::user_t)
  `AXI_TYPEDEF_REQ_T(ctrl_req_t, top_pkg::axi_dev_aw_chan_t, ctrl_w_chan_t,
                     top_pkg::axi_dev_ar_chan_t)
  `AXI_TYPEDEF_RESP_T(ctrl_resp_t, top_pkg::axi_dev_b_chan_t, ctrl_r_chan_t)

  ctrl_req_t  ctrl_dw_req,  ctrl_req;
  ctrl_resp_t ctrl_dw_resp, ctrl_resp;

  axi_dw_converter #(
    .AxiMaxReads         (1),
    .AxiSlvPortDataWidth (top_pkg::AxiDataWidth),
    .AxiMstPortDataWidth (CtrlDataWidth),
    .AxiAddrWidth        (top_pkg::AxiAddrWidth),
    .AxiIdWidth          (top_pkg::AxiDevIdWidth),
    .aw_chan_t           (top_pkg::axi_dev_aw_chan_t),
    .mst_w_chan_t        (ctrl_w_chan_t),
    .slv_w_chan_t        (top_pkg::axi_w_chan_t),
    .b_chan_t            (top_pkg::axi_dev_b_chan_t),
    .ar_chan_t           (top_pkg::axi_dev_ar_chan_t),
    .mst_r_chan_t        (ctrl_r_chan_t),
    .slv_r_chan_t        (top_pkg::axi_dev_r_chan_t),
    .axi_mst_req_t       (ctrl_req_t),
    .axi_mst_resp_t      (ctrl_resp_t),
    .axi_slv_req_t       (top_pkg::axi_dev_req_t),
    .axi_slv_resp_t      (top_pkg::axi_dev_resp_t)
  ) u_ctrl_dw_converter (
    .clk_i      (clk_i),
    .rst_ni     (rst_ni),
    .slv_req_i  (axi_req_i),
    .slv_resp_o (axi_resp_o),
    .mst_req_o  (ctrl_dw_req),
    .mst_resp_i (ctrl_dw_resp)
  );

  // A register slice on every channel. The downsizer and the controller's control port both
  // have combinational paths between their handshake signals; joined directly they form a loop
  // through r_ready and b_ready (Vivado DRC LUTLP-1). Register accesses take a cycle longer.
  axi_cut #(
    .aw_chan_t  (top_pkg::axi_dev_aw_chan_t),
    .w_chan_t   (ctrl_w_chan_t),
    .b_chan_t   (top_pkg::axi_dev_b_chan_t),
    .ar_chan_t  (top_pkg::axi_dev_ar_chan_t),
    .r_chan_t   (ctrl_r_chan_t),
    .axi_req_t  (ctrl_req_t),
    .axi_resp_t (ctrl_resp_t)
  ) u_ctrl_cut (
    .clk_i      (clk_i),
    .rst_ni     (rst_ni),
    .slv_req_i  (ctrl_dw_req),
    .slv_resp_o (ctrl_dw_resp),
    .mst_req_o  (ctrl_req),
    .mst_resp_i (ctrl_resp)
  );

  // Register reads are not capabilities.
  assign ctrl_resp.b.user = '0;
  assign ctrl_resp.r.user = '0;

  /////////
  // DMA //
  /////////

  // UsbOhciMocha's DMA port has 32-bit addresses, no ID and no lock, QoS, region, atomic or user
  // signals; those are 0 here.
  logic        dma_aw_valid, dma_w_valid, dma_w_last, dma_b_ready, dma_ar_valid, dma_r_ready;
  logic [31:0] dma_aw_addr, dma_ar_addr;
  logic [7:0]  dma_aw_len, dma_ar_len;
  logic [2:0]  dma_aw_size, dma_ar_size, dma_aw_prot, dma_ar_prot;
  logic [1:0]  dma_aw_burst, dma_ar_burst;
  logic [3:0]  dma_aw_cache, dma_ar_cache;
  top_pkg::data_t dma_w_data;
  top_pkg::strb_t dma_w_strb;

  always_comb begin
    dma_req_o          = '0;
    dma_req_o.aw_valid = dma_aw_valid;
    dma_req_o.aw.addr  = top_pkg::addr_t'(dma_aw_addr);
    dma_req_o.aw.len   = dma_aw_len;
    dma_req_o.aw.size  = dma_aw_size;
    dma_req_o.aw.burst = dma_aw_burst;
    dma_req_o.aw.cache = dma_aw_cache;
    dma_req_o.aw.prot  = dma_aw_prot;
    dma_req_o.w_valid  = dma_w_valid;
    dma_req_o.w.data   = dma_w_data;
    dma_req_o.w.strb   = dma_w_strb;
    dma_req_o.w.last   = dma_w_last;
    dma_req_o.w.user   = '0;  // never a capability: the tag controller clears the tag
    dma_req_o.b_ready  = dma_b_ready;
    dma_req_o.ar_valid = dma_ar_valid;
    dma_req_o.ar.addr  = top_pkg::addr_t'(dma_ar_addr);
    dma_req_o.ar.len   = dma_ar_len;
    dma_req_o.ar.size  = dma_ar_size;
    dma_req_o.ar.burst = dma_ar_burst;
    dma_req_o.ar.cache = dma_ar_cache;
    dma_req_o.ar.prot  = dma_ar_prot;
    dma_req_o.r_ready  = dma_r_ready;
  end

  ////////////////////
  // The controller //
  ////////////////////

  UsbOhciMocha u_usb_ohci (
    // DMA write address
    .io_dma_aw_valid         (dma_aw_valid),
    .io_dma_aw_ready         (dma_resp_i.aw_ready),
    .io_dma_aw_payload_addr  (dma_aw_addr),
    .io_dma_aw_payload_len   (dma_aw_len),
    .io_dma_aw_payload_size  (dma_aw_size),
    .io_dma_aw_payload_burst (dma_aw_burst),
    .io_dma_aw_payload_cache (dma_aw_cache),
    .io_dma_aw_payload_prot  (dma_aw_prot),
    // DMA write data
    .io_dma_w_valid          (dma_w_valid),
    .io_dma_w_ready          (dma_resp_i.w_ready),
    .io_dma_w_payload_data   (dma_w_data),
    .io_dma_w_payload_strb   (dma_w_strb),
    .io_dma_w_payload_last   (dma_w_last),
    // DMA write response
    .io_dma_b_valid          (dma_resp_i.b_valid),
    .io_dma_b_ready          (dma_b_ready),
    .io_dma_b_payload_resp   (dma_resp_i.b.resp),
    // DMA read address
    .io_dma_ar_valid         (dma_ar_valid),
    .io_dma_ar_ready         (dma_resp_i.ar_ready),
    .io_dma_ar_payload_addr  (dma_ar_addr),
    .io_dma_ar_payload_len   (dma_ar_len),
    .io_dma_ar_payload_size  (dma_ar_size),
    .io_dma_ar_payload_burst (dma_ar_burst),
    .io_dma_ar_payload_cache (dma_ar_cache),
    .io_dma_ar_payload_prot  (dma_ar_prot),
    // DMA read data
    .io_dma_r_valid          (dma_resp_i.r_valid),
    .io_dma_r_ready          (dma_r_ready),
    .io_dma_r_payload_data   (dma_resp_i.r.data),
    .io_dma_r_payload_resp   (dma_resp_i.r.resp),
    .io_dma_r_payload_last   (dma_resp_i.r.last),

    // Control write address
    .io_ctrl_aw_valid          (ctrl_req.aw_valid),
    .io_ctrl_aw_ready          (ctrl_resp.aw_ready),
    .io_ctrl_aw_payload_addr   (ctrl_req.aw.addr[CtrlAddrWidth-1:0]),
    .io_ctrl_aw_payload_id     (ctrl_req.aw.id),
    .io_ctrl_aw_payload_region (ctrl_req.aw.region),
    .io_ctrl_aw_payload_len    (ctrl_req.aw.len),
    .io_ctrl_aw_payload_size   (ctrl_req.aw.size),
    .io_ctrl_aw_payload_burst  (ctrl_req.aw.burst),
    .io_ctrl_aw_payload_lock   (ctrl_req.aw.lock),
    .io_ctrl_aw_payload_cache  (ctrl_req.aw.cache),
    .io_ctrl_aw_payload_qos    (ctrl_req.aw.qos),
    .io_ctrl_aw_payload_prot   (ctrl_req.aw.prot),
    // Control write data
    .io_ctrl_w_valid           (ctrl_req.w_valid),
    .io_ctrl_w_ready           (ctrl_resp.w_ready),
    .io_ctrl_w_payload_data    (ctrl_req.w.data),
    .io_ctrl_w_payload_strb    (ctrl_req.w.strb),
    .io_ctrl_w_payload_last    (ctrl_req.w.last),
    // Control write response
    .io_ctrl_b_valid           (ctrl_resp.b_valid),
    .io_ctrl_b_ready           (ctrl_req.b_ready),
    .io_ctrl_b_payload_id      (ctrl_resp.b.id),
    .io_ctrl_b_payload_resp    (ctrl_resp.b.resp),
    // Control read address
    .io_ctrl_ar_valid          (ctrl_req.ar_valid),
    .io_ctrl_ar_ready          (ctrl_resp.ar_ready),
    .io_ctrl_ar_payload_addr   (ctrl_req.ar.addr[CtrlAddrWidth-1:0]),
    .io_ctrl_ar_payload_id     (ctrl_req.ar.id),
    .io_ctrl_ar_payload_region (ctrl_req.ar.region),
    .io_ctrl_ar_payload_len    (ctrl_req.ar.len),
    .io_ctrl_ar_payload_size   (ctrl_req.ar.size),
    .io_ctrl_ar_payload_burst  (ctrl_req.ar.burst),
    .io_ctrl_ar_payload_lock   (ctrl_req.ar.lock),
    .io_ctrl_ar_payload_cache  (ctrl_req.ar.cache),
    .io_ctrl_ar_payload_qos    (ctrl_req.ar.qos),
    .io_ctrl_ar_payload_prot   (ctrl_req.ar.prot),
    // Control read data
    .io_ctrl_r_valid           (ctrl_resp.r_valid),
    .io_ctrl_r_ready           (ctrl_req.r_ready),
    .io_ctrl_r_payload_data    (ctrl_resp.r.data),
    .io_ctrl_r_payload_id      (ctrl_resp.r.id),
    .io_ctrl_r_payload_resp    (ctrl_resp.r.resp),
    .io_ctrl_r_payload_last    (ctrl_resp.r.last),

    .io_interrupt              (irq_o),

    // The root port, in the PHY clock domain
    .io_usb_0_dp_read            (usb_dp_read),
    .io_usb_0_dp_write           (usb_dp_write),
    .io_usb_0_dp_writeEnable     (usb_write_en),
    .io_usb_0_dm_read            (usb_dm_read),
    .io_usb_0_dm_write           (usb_dm_write),
    .io_usb_0_dm_writeEnable     ( ),  // the same as dp's
    .io_management_0_overcurrent (usb_overcurrent),
    .io_management_0_power       (usb_power),

    .phy_clk     (clk_ulpi),
    .phy_resetn  (rst_phy_n),
    .ctrl_clk    (clk_i),
    .ctrl_resetn (rst_ni)
  );

endmodule
