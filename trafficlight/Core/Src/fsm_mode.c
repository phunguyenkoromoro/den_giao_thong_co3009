#include "fsm_mode.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"

void fsm_mode_switch(Mode next)
{
    mode = next;
    switch (next) {
    case MODE_AUTO:   fsm_automatic_enter(); break;
    case MODE_MANUAL: fsm_manual_enter();    break;
    case MODE_TUNING: fsm_tuning_enter();    break;
    }
}

void fsm_run(void)
{
    switch (mode) {
    case MODE_AUTO:   fsm_automatic_run(); break;
    case MODE_MANUAL: fsm_manual_run();    break;
    case MODE_TUNING: fsm_tuning_run();    break;
    }
}
