
#pragma once
#include <systemc.h>

enum APBState
{
    IDLE,
    SETUP,
    ACCESS
};

SC_MODULE(APBMaster)
{
    sc_in<bool> clk;
    sc_in<bool> start;
    sc_in<bool> pready;

    sc_out<bool> psel;
    sc_out<bool> penable;

    APBState state;

    void fsm()
    {
        psel.write(false);
        penable.write(false);

        state = IDLE;

        while (true)
        {
            wait(clk.posedge_event());

            switch (state)
            {
                case IDLE:
                    psel.write(false);
                    penable.write(false);

                    if (start.read())
                    {
                        psel.write(true);
                        penable.write(false);
                        state = SETUP;
                    }
                    break;

                case SETUP:
                    psel.write(true);
                    penable.write(true);
                    state = ACCESS;
                    break;

                case ACCESS:
                    psel.write(true);
                    penable.write(true);

                    if (pready.read())
                    {
                        psel.write(false);
                        penable.write(false);
                        state = IDLE;
                    }
                    break;
            }
        }
    }

    SC_CTOR(APBMaster)
    {
        SC_THREAD(fsm);
    }
};