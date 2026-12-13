#pragma once
#include <systemc.h>

SC_MODULE(APBSlave)
{
    sc_in<bool> clk;

    sc_in<bool> psel;
    sc_in<bool> penable;
    sc_in<bool> pwrite;

    sc_in<sc_uint<32>> paddr;
    sc_in<sc_uint<32>> pwdata;
    sc_in<sc_uint<4>> pstrb;

    sc_out<bool> pready;
    sc_out<sc_uint<32>> prdata;
    sc_out<bool> pslverr;

    sc_uint<32> memory[256];

    sc_signal<int> wait_counter;

    // Combinational response
    void response_logic()
    {
        pready.write(false);
        prdata.write(0);
        pslverr.write(false);

        if (psel.read() && penable.read())
        {
            if ((paddr.read() % 4) != 0)
            {
                pready.write(true);
                pslverr.write(true);
            }
            else if (wait_counter.read() < 2)
            {
                pready.write(false);
            }
            else
            {
                pready.write(true);

                unsigned index =
                    (paddr.read() & 0x3FF) / 4;

                if (index < 256)
                {
                    if (!pwrite.read())
                        prdata.write(memory[index]);
                }
                else
                {
                    pslverr.write(true);
                }
            }
        }
        else
        {
            pready.write(true);
        }
    }

    // Clocked wait-state counter
    void wait_counter_logic()
    {
        if (psel.read() && penable.read())
        {
            if (wait_counter.read() < 2)
            {
                wait_counter.write(
                    wait_counter.read() + 1
                );
            }
        }
        else
        {
            wait_counter.write(0);
        }
    }

    // Clocked write operation
    void write_logic()
    {
        if (psel.read() &&
            penable.read() &&
            pready.read() &&
            pwrite.read() &&
            !pslverr.read())
        {
            unsigned index =
                (paddr.read() & 0x3FF) / 4;

            if (index < 256)
            {
                for (int i = 0; i < 4; i++)
                {
                    if (pstrb.read()[i])
                    {
                        sc_uint<8> byte_data =
                            pwdata.read().range(
                                8*i + 7,
                                8*i
                            );

                        memory[index].range(
                            8*i + 7,
                            8*i
                        ) = byte_data;
                    }
                }
            }
        }
    }

    SC_CTOR(APBSlave)
    {
        wait_counter.write(0);

        for (int i = 0; i < 256; i++)
            memory[i] = 0;

        SC_METHOD(response_logic);

        sensitive << psel
                  << penable
                  << pwrite
                  << paddr
                  << pwdata
                  << pstrb
                  << wait_counter;

        SC_METHOD(wait_counter_logic);
        sensitive << clk.pos();

        SC_METHOD(write_logic);
        sensitive << clk.pos();
    }
};