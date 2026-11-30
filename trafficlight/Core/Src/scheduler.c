#include "scheduler.h"
#include "main.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count;
static uint32_t SCH_next_id;

static void SCH_Arm(void)
{
    if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

static void SCH_Insert(sTask t)
{
    uint32_t sum = 0;
    uint32_t i = 0;
    while (i < SCH_count && t.Delay >= sum + SCH_tasks_G[i].Delay) {
        sum += SCH_tasks_G[i].Delay;
        i++;
    }
    t.Delay -= sum;
    if (i < SCH_count) {
        SCH_tasks_G[i].Delay -= t.Delay;
    }
    for (uint32_t j = SCH_count; j > i; j--) {
        SCH_tasks_G[j] = SCH_tasks_G[j - 1];
    }
    SCH_tasks_G[i] = t;
    SCH_count++;
    SCH_Arm();
}

static void SCH_Remove(uint32_t index)
{
    uint32_t removed = SCH_tasks_G[index].Delay;
    for (uint32_t j = index; j + 1 < SCH_count; j++) {
        SCH_tasks_G[j] = SCH_tasks_G[j + 1];
    }
    SCH_count--;
    if (index < SCH_count) {
        SCH_tasks_G[index].Delay += removed;
    }
    SCH_Arm();
}

void SCH_Init(void)
{
    SCH_count = 0;
    SCH_next_id = 1;
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD)
{
    if (SCH_count >= SCH_MAX_TASKS) {
        return 0;
    }
    sTask t = { pFunc, DELAY, PERIOD, 0, SCH_next_id++ };
    __disable_irq();
    SCH_Insert(t);
    __enable_irq();
    return t.TaskID;
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    uint8_t found = 0;
    __disable_irq();
    for (uint32_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            SCH_Remove(i);
            found = 1;
            break;
        }
    }
    __enable_irq();
    return found;
}

void SCH_Update(void)
{
    if (SCH_count == 0) return;
    if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
    if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

void SCH_Dispatch_Tasks(void)
{
    while (SCH_count > 0 && SCH_tasks_G[0].RunMe) {
        sTask t = SCH_tasks_G[0];
        __disable_irq();
        SCH_Remove(0);
        if (t.Period > 0) {
            t.Delay = t.Period;
            t.RunMe = 0;
            SCH_Insert(t);
        }
        __enable_irq();
        t.pTask();
    }
}
