#include <systemc.h>

#include "apb_master.h"
#include "apb_slave.h"
#include "apb_interconnect.h"

int sc_main(int argc, char* argv[])
{
    sc_clock clk("clk", 10, SC_NS);

    sc_signal<bool> start;
    sc_signal<bool> psel;
    sc_signal<bool> penable;
    sc_signal<bool> pready;

    sc_signal<bool> pwrite;
    sc_signal<sc_uint<32>> paddr;
    sc_signal<sc_uint<32>> pwdata;
    sc_signal<sc_uint<4>> pstrb;

    sc_signal<sc_uint<32>> prdata;
    sc_signal<bool> pslverr;

    sc_signal<bool> s0_psel;
    sc_signal<bool> s0_pready;
    sc_signal<sc_uint<32>> s0_prdata;
    sc_signal<bool> s0_pslverr;

    sc_signal<bool> s1_psel;
    sc_signal<bool> s1_pready;
    sc_signal<sc_uint<32>> s1_prdata;
    sc_signal<bool> s1_pslverr;

    sc_signal<sc_uint<4>> transaction_id;
    sc_signal<sc_uint<2>> phase;

    APBMaster master("master");

    APBInterconnect interconnect("interconnect");

    APBSlave slave0("slave0");

    APBSlave slave1("slave1");

    master.clk(clk);
    master.start(start);
    master.pready(pready);
    master.psel(psel);
    master.penable(penable);

    interconnect.psel(psel);
    interconnect.penable(penable);
    interconnect.pwrite(pwrite);
    interconnect.paddr(paddr);
    interconnect.pwdata(pwdata);

    interconnect.pready(pready);
    interconnect.prdata(prdata);
    interconnect.pslverr(pslverr);

    interconnect.s0_psel(s0_psel);
    interconnect.s0_pready(s0_pready);
    interconnect.s0_prdata(s0_prdata);
    interconnect.s0_pslverr(s0_pslverr);

    interconnect.s1_psel(s1_psel);
    interconnect.s1_pready(s1_pready);
    interconnect.s1_prdata(s1_prdata);
    interconnect.s1_pslverr(s1_pslverr);

    slave0.clk(clk);
    slave0.psel(s0_psel);
    slave0.penable(penable);
    slave0.pwrite(pwrite);
    slave0.paddr(paddr);
    slave0.pwdata(pwdata);
    slave0.pstrb(pstrb);

    slave0.pready(s0_pready);
    slave0.prdata(s0_prdata);
    slave0.pslverr(s0_pslverr);

    slave1.clk(clk);
    slave1.psel(s1_psel);
    slave1.penable(penable);
    slave1.pwrite(pwrite);
    slave1.paddr(paddr);
    slave1.pwdata(pwdata);
    slave1.pstrb(pstrb);

    slave1.pready(s1_pready);
    slave1.prdata(s1_prdata);
    slave1.pslverr(s1_pslverr);

    start = false;
    pwrite = false;
    paddr = 0;
    pwdata = 0;
    pstrb = 0xF;

    transaction_id = 0;
    phase = 0;

    sc_trace_file* trace_file =
        sc_create_vcd_trace_file("apb_wave");

    trace_file->set_time_unit(1, SC_NS);

    sc_trace(trace_file, clk, "PCLK");

    sc_trace(trace_file, start, "START");
    sc_trace(trace_file, psel, "PSEL");
    sc_trace(trace_file, penable, "PENABLE");

    sc_trace(trace_file, paddr, "PADDR");
    sc_trace(trace_file, pwrite, "PWRITE");
    sc_trace(trace_file, pwdata, "PWDATA");
    sc_trace(trace_file, pstrb, "PSTRB");

    sc_trace(trace_file, pready, "PREADY");
    sc_trace(trace_file, prdata, "PRDATA");
    sc_trace(trace_file, pslverr, "PSLVERR");

    sc_trace(trace_file, s0_psel, "SLAVE0_SELECT");
    sc_trace(trace_file, s1_psel, "SLAVE1_SELECT");

    sc_trace(trace_file, s0_pready, "S0_READY");
    sc_trace(trace_file, s1_pready, "S1_READY");

    sc_trace(trace_file, s0_prdata, "S0_RDATA");
    sc_trace(trace_file, s1_prdata, "S1_RDATA");

    sc_trace(trace_file, transaction_id, "TRANSACTION_ID");
    sc_trace(trace_file, phase, "PHASE");

    sc_start(2, SC_NS);

    unsigned transaction_number = 0;

    auto transaction = [&](bool write,
                           unsigned address,
                           unsigned data,
                           unsigned strobe = 0xF)
    {
        transaction_number++;

        transaction_id = transaction_number;

        // SETUP marker
        phase = 1;

        // Prepare bus signals
        pwrite = write;
        paddr = address;
        pwdata = data;
        pstrb = strobe;

        cout << "\n====================================\n";

        cout << "TRANSACTION ID: "
             << transaction_number << endl;

        cout << (write ? "WRITE" : "READ");

        cout << " ADDRESS: 0x"
             << hex << address << endl;

        if (write)
        {
            cout << "WRITE DATA: 0x"
                 << hex << data << endl;

            cout << "PSTRB: 0x"
                 << hex << strobe << endl;
        }

        start = true;

        sc_start(10, SC_NS);

        start = false;

        sc_start(10, SC_NS);

        phase = 2;

        cout << "ACCESS PHASE STARTED" << endl;

        unsigned wait_cycles = 0;

        while (!pready.read())
        {
            wait_cycles++;

            cout << "WAIT STATE "
                 << wait_cycles
                 << " : PREADY = 0"
                 << endl;

            sc_start(10, SC_NS);
        }

        phase = 3;

        cout << "\nTRANSFER COMPLETE" << endl;

        cout << "PSEL: "
             << psel
             << " PENABLE: "
             << penable
             << " PREADY: "
             << pready
             << endl;

        cout << "SLAVE 0 SELECTED: "
             << s0_psel
             << endl;

        cout << "SLAVE 1 SELECTED: "
             << s1_psel
             << endl;

        cout << "READ DATA: 0x"
             << prdata.read().to_string(SC_HEX)
             << endl;

        cout << "PSLVERR: "
             << pslverr
             << endl;

        cout << "WAIT CYCLES: "
             << wait_cycles
             << endl;

        sc_start(10, SC_NS);

        phase = 0;

        sc_start(2, SC_NS);
    };

    transaction(true,
                0x0004,
                0x12345678);

    transaction(false,
                0x0004,
                0);

    transaction(true,
                0x0004,
                0xAABBCCDD,
                0x3);

    transaction(false,
                0x0004,
                0);

    transaction(true,
                0x1004,
                0xABCDEF01);

    transaction(false,
                0x1004,
                0);

    transaction(false,
                0x5000,
                0);

    cout << "\n====================================\n";
    cout << "ALL APB TESTS COMPLETED\n";
    cout << "TOTAL TRANSACTIONS: "
         << transaction_number << endl;
    cout << "====================================\n";

    // Close GTKWave file
    sc_close_vcd_trace_file(trace_file);

    return 0;
}