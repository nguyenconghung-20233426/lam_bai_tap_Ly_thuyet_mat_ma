#ifndef FSM_H
#define FSM_H

#include <stdint.h>

typedef struct
{
    uint32_t R1;
    uint32_t R2;
} FSM_State;

void FSM_init(FSM_State *fsm);

uint32_t FSM_step(FSM_State *fsm, const uint32_t s[10]);

#endif