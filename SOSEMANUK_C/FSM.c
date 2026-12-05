#include <stdint.h>
#include "FSM.h"
#include "smath.h"


/* Khoi tao FSM */
void FSM_init(FSM_State *fsm)
{
    fsm->R1 = 0;
    fsm->R2 = 0;
}

/* Thuc hien mot buoc FSM */
uint32_t FSM_step(FSM_State *fsm, const uint32_t s[10])
{
    uint32_t r1_cu;
    uint32_t gia_tri_chon;
    uint32_t f;

    /* Luu gia tri R1 cu */
    r1_cu = fsm->R1;

    /* Chon gia tri dua tren bit cuoi cua R1 */
    if (r1_cu & 1U)
    {
        gia_tri_chon = s[0] ^ s[7];
    }
    else
    {
        gia_tri_chon = s[0];
    }

    /* Cap nhat R1 */
    fsm->R1 = fsm->R2 + gia_tri_chon;

    /* Cap nhat R2 */
    fsm->R2 = trans(r1_cu);

    /* Tao dau ra FSM */
    f = (s[9] + fsm->R1) ^ fsm->R2;

    return f;
}
