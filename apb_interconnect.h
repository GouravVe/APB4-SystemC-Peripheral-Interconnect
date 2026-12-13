#pragma once
#include <systemc.h>

SC_MODULE(APBInterconnect)
{
    // Master inputs
    sc_in<bool> psel;
    sc_in<bool> penable;
    sc_in<bool> pwrite;

    sc_in<sc_uint<32>> paddr;
    sc_in<sc_uint<32>> pwdata;

    // Master response outputs
    sc_out<bool> pready;
    sc_out<sc_uint<32>> prdata;
    sc_out<bool> pslverr;

    // Slave 0
    sc_out<bool> s0_psel;
    sc_in<bool> s0_pready;
    sc_in<sc_uint<32>> s0_prdata;
    sc_in<bool> s0_pslverr;

    // Slave 1
    sc_out<bool> s1_psel;
    sc_in<bool> s1_pready;
    sc_in<sc_uint<32>> s1_prdata;
    sc_in<bool> s1_pslverr;

    void decode()
    {
        // Default outputs
        s0_psel.write(false);
        s1_psel.write(false);

        pready.write(true);
        prdata.write(0);
        pslverr.write(false);

        // Slave 0 address range
        if (paddr.read() >= 0x0000 &&
            paddr.read() <= 0x03FF)
        {
            s0_psel.write(psel.read());

            pready.write(s0_pready.read());
            prdata.write(s0_prdata.read());
            pslverr.write(s0_pslverr.read());
        }

        // Slave 1 address range
        else if (paddr.read() >= 0x1000 &&
                 paddr.read() <= 0x13FF)
        {
            s1_psel.write(psel.read());

            pready.write(s1_pready.read());
            prdata.write(s1_prdata.read());
            pslverr.write(s1_pslverr.read());
        }

        // Invalid address
        else
        {
            pready.write(true);
            prdata.write(0);

            if (psel.read() && penable.read())
                pslverr.write(true);
        }
    }

    SC_CTOR(APBInterconnect)
    {
        SC_METHOD(decode);

        sensitive << psel
                  << penable
                  << pwrite
                  << paddr
                  << pwdata
                  << s0_pready
                  << s0_prdata
                  << s0_pslverr
                  << s1_pready
                  << s1_prdata
                  << s1_pslverr;
    }
};