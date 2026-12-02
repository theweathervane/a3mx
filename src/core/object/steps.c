/* The step dispatchers the tests run (step.h): each calls the handler its table holds for one of the
 * caller's step numbers, with the arguments it was given.
 *
 * One line each, in address order (the translator finds SFA_FUNC lines, not macros that expand to
 * them). run_step: the step it reads from its first argument, the table of handlers, and the register
 * the original leaves the handler in (5: a1 with the table in a2; 6: a2 with the table in a3).
 * run_step_with: the handler also gets the object's owner. run_step_then: the step, then the routines
 * named (an object's whole frame: its step, its animation, its drawing).
 * The names carry the address until the object each belongs to is decompiled and named.
 */
#include "step.h"

#include "../guest_mem.h"

/* what the whole-frame dispatchers run after the step (all take the object) */
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08855DBC(Cpu *c);
void f_08862DF8(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_088AD42C(Cpu *c);
void f_088AD538(Cpu *c);
void f_088ADB28(Cpu *c);
void f_088ADC44(Cpu *c);
void f_088AE240(Cpu *c);
void f_088B1D10(Cpu *c);
void f_088B4EBC(Cpu *c);

SFA_FUNC(08818CE0, step_08818CE0) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A078B4u, 0x08818D10u, f_08821424, NULL); }
SFA_FUNC(08818EE8, step_08818EE8) { run_step(c, *B(ARG(0) + 128), 0x08A07900u, 5, 0x08818F10u); }
SFA_FUNC(08824F28, step_08824F28) { run_step(c, *H(ARG(0) + 8), 0x08A0E1F4u, 6, 0x08824F50u); }
SFA_FUNC(08826684, step_08826684) { run_step(c, *H(ARG(0) + 8), 0x08A0E274u, 6, 0x088266ACu); }
SFA_FUNC(0882BEA0, step_0882BEA0) { run_step(c, *H(ARG(0) + 4), 0x08A0F160u, 6, 0x0882BEC8u); }
SFA_FUNC(0883087C, step_0883087C) { run_step(c, *H(ARG(0) + 4), 0x08A0F3FCu, 6, 0x088308A4u); }
SFA_FUNC(08831B34, step_08831B34) { run_step(c, *H(ARG(0) + 10), 0x08A0F634u, 6, 0x08831B5Cu); }
SFA_FUNC(08832C28, step_08832C28) { run_step(c, *H(ARG(0) + 4), 0x08A0F800u, 6, 0x08832C50u); }
SFA_FUNC(08837B5C, step_08837B5C) { run_step(c, *H(ARG(0) + 2), 0x08A12010u, 6, 0x08837B84u); }
SFA_FUNC(08845530, step_08845530) { run_step(c, *B(ARG(0) + 3), 0x08A13020u, 5, 0x08845558u); }
SFA_FUNC(0884559C, step_0884559C) { run_step(c, *B(ARG(0) + 4), 0x08A13040u, 5, 0x088455C4u); }
SFA_FUNC(08846B10, step_08846B10) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A132D8u, 0x08846B40u, f_08821424, NULL); }
SFA_FUNC(08854C9C, step_08854C9C) { run_step(c, *B(ARG(0) + 3), 0x08A16D30u, 5, 0x08854CC4u); }
SFA_FUNC(08855078, step_08855078) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A16D74u, 0x088550A8u, f_08855DBC, NULL); }
SFA_FUNC(08855588, step_08855588) { run_step(c, *B(ARG(0) + 4), 0x08A16DCCu, 5, 0x088555B0u); }
SFA_FUNC(088556F8, step_088556F8) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A16DDCu, 0x08855728u, f_08855DBC, NULL); }
SFA_FUNC(08855740, step_08855740) { run_step(c, *B(ARG(0) + 6), 0x08A16DE8u, 5, 0x08855768u); }
SFA_FUNC(08855EB8, step_08855EB8) { run_step(c, *B(ARG(0) + 3), 0x08A16E18u, 5, 0x08855EE0u); }
SFA_FUNC(08856008, step_08856008) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A16E68u, 0x08856038u, f_088219B0, f_088215C4); }
SFA_FUNC(0885626C, step_0885626C) { run_step(c, *B(ARG(0) + 5), 0x08A16E88u, 5, 0x08856294u); }
SFA_FUNC(08856448, step_08856448) { run_step(c, *B(ARG(0) + 5), 0x08A16EA4u, 5, 0x08856470u); }
SFA_FUNC(088565D4, step_088565D4) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A16EC4u, 0x08856604u, f_088215C4, NULL); }
SFA_FUNC(08856B04, step_08856B04) { run_step(c, *B(ARG(0) + 4), 0x08A16F24u, 5, 0x08856B2Cu); }
SFA_FUNC(08856C2C, step_08856C2C) { run_step(c, *B(ARG(0) + 4), 0x08A16F48u, 5, 0x08856C54u); }
SFA_FUNC(08856CE0, step_08856CE0) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A16F58u, 0x08856D10u, f_088219B0, f_08821424); }
SFA_FUNC(08856E80, step_08856E80) { run_step(c, *B(ARG(0) + 4), 0x08A16F6Cu, 5, 0x08856EA8u); }
SFA_FUNC(088572B0, step_088572B0) { run_step(c, *B(ARG(0) + 4), 0x08A16F9Cu, 5, 0x088572D8u); }
SFA_FUNC(0885751C, step_0885751C) { run_step(c, *B(ARG(0) + 5), 0x08A16FD4u, 5, 0x08857544u); }
SFA_FUNC(088576B8, step_088576B8) { run_step(c, *B(ARG(0) + 4), 0x08A16FE4u, 5, 0x088576E0u); }
SFA_FUNC(08857CC8, step_08857CC8) { run_step(c, *B(ARG(0) + 7), 0x08A171D8u, 6, 0x08857CF0u); }
SFA_FUNC(08857E64, step_08857E64) { run_step(c, *B(ARG(0) + 7), 0x08A171ECu, 6, 0x08857E8Cu); }
SFA_FUNC(088588EC, step_088588EC) { run_step(c, *B(ARG(0) + 4), 0x08A1775Cu, 5, 0x08858914u); }
SFA_FUNC(08858B50, step_08858B50) { run_step(c, *B(ARG(0) + 4), 0x08A17F58u, 5, 0x08858B78u); }
SFA_FUNC(08859DE0, step_08859DE0) { run_step(c, *B(ARG(0) + 7), 0x08A1913Cu, 5, 0x08859E08u); }
SFA_FUNC(0885A248, step_0885A248) { run_step(c, *B(ARG(0) + 7), 0x08A1914Cu, 5, 0x0885A270u); }
SFA_FUNC(0885A6CC, step_0885A6CC) { run_step(c, *B(ARG(0) + 7), 0x08A1915Cu, 5, 0x0885A6F4u); }
SFA_FUNC(0885A9CC, step_0885A9CC) { run_step(c, *B(ARG(0) + 7), 0x08A19164u, 5, 0x0885A9F4u); }
SFA_FUNC(0885B4B0, step_0885B4B0) { run_step(c, *B(ARG(0) + 7), 0x08A19188u, 5, 0x0885B4D8u); }
SFA_FUNC(0885B828, step_0885B828) { run_step(c, *B(ARG(0) + 7), 0x08A19190u, 5, 0x0885B850u); }
SFA_FUNC(0885C238, step_0885C238) { run_step_then(c, ARG(0), *B(ARG(0) + 6), 0x08A191C8u, 0x0885C268u, f_08862DF8, NULL); }
SFA_FUNC(0885C280, step_0885C280) { run_step(c, *B(ARG(0) + 7), 0x08A191D4u, 5, 0x0885C2A8u); }
SFA_FUNC(0885D1C4, step_0885D1C4) { run_step(c, *B(ARG(0) + 7), 0x08A19290u, 5, 0x0885D1ECu); }
SFA_FUNC(0885D338, step_0885D338) { run_step(c, *B(ARG(0) + 7), 0x08A192A0u, 5, 0x0885D360u); }
SFA_FUNC(0885D96C, step_0885D96C) { run_step(c, *B(ARG(0) + 7), 0x08A192C8u, 5, 0x0885D994u); }
SFA_FUNC(0885DAC8, step_0885DAC8) { run_step(c, *B(ARG(0) + 7), 0x08A192D0u, 5, 0x0885DAF0u); }
SFA_FUNC(0885E1F4, step_0885E1F4) { run_step(c, *B(ARG(0) + 7), 0x08A19308u, 5, 0x0885E21Cu); }
SFA_FUNC(088743CC, step_088743CC) { run_step(c, (uint32_t)S8(ARG(0) + 255), 0x08A21FF0u, 6, 0x088743F4u); }
SFA_FUNC(08874400, step_08874400) { run_step(c, (uint32_t)S8(ARG(1) + 255), 0x08A2200Cu, 6, 0x08874428u); }
SFA_FUNC(088775DC, step_088775DC) { run_step(c, (uint32_t)S8(ARG(0) + 488), 0x08A224C8u, 6, 0x08877604u); }
SFA_FUNC(08877F88, step_08877F88) { run_step(c, (uint32_t)S8(ARG(0) + 488), 0x08A2251Cu, 6, 0x08877FB0u); }
SFA_FUNC(0887837C, step_0887837C) { run_step(c, (uint32_t)S8(ARG(0) + 488), 0x08A2253Cu, 6, 0x088783A4u); }
SFA_FUNC(088789EC, step_088789EC) { run_step(c, (uint32_t)S8(ARG(0) + 488), 0x08A2258Cu, 6, 0x08878A14u); }
SFA_FUNC(08879F90, step_08879F90) { run_step(c, (uint32_t)S8(ARG(0) + 488), 0x08A2263Cu, 6, 0x08879FB8u); }
SFA_FUNC(0887A154, step_0887A154) { run_step(c, (uint32_t)S8(ARG(0) + 488), 0x08A2264Cu, 6, 0x0887A17Cu); }
SFA_FUNC(0887A300, step_0887A300) { run_step(c, (uint32_t)S16(ARG(0) + 486), 0x08A22658u, 5, 0x0887A328u); }
SFA_FUNC(0887A400, step_0887A400) { run_step(c, *B(ARG(0) + 482), 0x08A22664u, 5, 0x0887A428u); }
SFA_FUNC(0887A434, step_0887A434) { run_step(c, *B(ARG(0) + 483), 0x08A22684u, 5, 0x0887A45Cu); }
SFA_FUNC(0887AA70, step_0887AA70) { run_step(c, *B(ARG(0) + 483), 0x08A226BCu, 5, 0x0887AA98u); }
SFA_FUNC(0887D548, step_0887D548) { run_step(c, *B(ARG(0) + 4), 0x08A24274u, 5, 0x0887D570u); }
SFA_FUNC(0887DAC8, step_0887DAC8) { run_step(c, *B(ARG(0) + 3), 0x08A24314u, 5, 0x0887DAF0u); }
SFA_FUNC(0887E060, step_0887E060) { run_step(c, *B(ARG(0) + 4), 0x08A2446Cu, 5, 0x0887E088u); }
SFA_FUNC(0887E950, step_0887E950) { run_step(c, *B(ARG(0) + 4), 0x08A24480u, 5, 0x0887E978u); }
SFA_FUNC(0887F250, step_0887F250) { run_step(c, *B(ARG(0) + 4), 0x08A24588u, 5, 0x0887F278u); }
SFA_FUNC(08880704, step_08880704) { run_step(c, *B(ARG(0) + 4), 0x08A24A2Cu, 5, 0x0888072Cu); }
SFA_FUNC(08880CA8, step_08880CA8) { run_step(c, *B(ARG(0) + 3), 0x08A24A58u, 5, 0x08880CD0u); }
SFA_FUNC(08880CDC, step_08880CDC) { run_step(c, *B(ARG(0) + 4), 0x08A24A88u, 5, 0x08880D04u); }
SFA_FUNC(08880EA0, step_08880EA0) { run_step(c, *B(ARG(0) + 4), 0x08A24AC4u, 5, 0x08880EC8u); }
SFA_FUNC(08881078, step_08881078) { run_step(c, *B(ARG(0) + 4), 0x08A24AF4u, 5, 0x088810A0u); }
SFA_FUNC(08881194, step_08881194) { run_step(c, *B(ARG(0) + 4), 0x08A24B04u, 5, 0x088811BCu); }
SFA_FUNC(088813B8, step_088813B8) { run_step(c, *B(ARG(0) + 4), 0x08A24B3Cu, 5, 0x088813E0u); }
SFA_FUNC(08881458, step_08881458) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A24B4Cu, 0x08881488u, f_088215C4, NULL); }
SFA_FUNC(088816D4, step_088816D4) { run_step(c, *B(ARG(0) + 4), 0x08A24B7Cu, 5, 0x088816FCu); }
SFA_FUNC(08881814, step_08881814) { run_step(c, *B(ARG(0) + 4), 0x08A24B8Cu, 5, 0x0888183Cu); }
SFA_FUNC(088819C0, step_088819C0) { run_step(c, *B(ARG(0) + 4), 0x08A24BC8u, 5, 0x088819E8u); }
SFA_FUNC(08881DF8, step_08881DF8) { run_step(c, *B(ARG(0) + 4), 0x08A24C28u, 5, 0x08881E20u); }
SFA_FUNC(08885A10, step_08885A10) { run_step(c, *B(ARG(0) + 4), 0x08A25888u, 5, 0x08885A38u); }
SFA_FUNC(088870D8, step_088870D8) { run_step(c, *B(ARG(0) + 4), 0x08A25A38u, 5, 0x08887100u); }
SFA_FUNC(08887B88, step_08887B88) { run_step(c, *B(ARG(0) + 128), 0x08A25B28u, 5, 0x08887BB0u); }
SFA_FUNC(08887D20, step_08887D20) { run_step(c, *B(ARG(0) + 92), 0x08A25B58u, 5, 0x08887D48u); }
SFA_FUNC(088884C8, step_088884C8) { run_step(c, *B(ARG(0) + 128), 0x08A2615Cu, 5, 0x088884F0u); }
SFA_FUNC(088884FC, step_088884FC) { *B(ARG(0) + 128) = (uint8_t)(*B(ARG(0) + 128) + 1); *B(ARG(0) + 93) = 1; *B(ARG(0) + 3) = 0; run_step(c, *B(ARG(0) + 92), 0x08A26168u, 5, 0x0888853Cu); }
SFA_FUNC(088888B4, step_088888B4) { run_step(c, *B(ARG(0) + 92), 0x08A261A0u, 5, 0x088888DCu); }
SFA_FUNC(088891CC, step_088891CC) { run_step(c, *B(ARG(0) + 128), 0x08A262C0u, 5, 0x088891F4u); }
SFA_FUNC(0888940C, step_0888940C) { run_step(c, *B(ARG(0) + 128), 0x08A264ACu, 5, 0x08889434u); }
SFA_FUNC(08889590, step_08889590) { run_step(c, *B(ARG(0) + 128), 0x08A268E0u, 5, 0x088895B8u); }
SFA_FUNC(0888A364, step_0888A364) { run_step(c, *B(ARG(0) + 92), 0x08A26AD8u, 5, 0x0888A38Cu); }
SFA_FUNC(0888A920, step_0888A920) { run_step(c, *B(ARG(0) + 128), 0x08A26B20u, 5, 0x0888A948u); }
SFA_FUNC(0888AAC8, step_0888AAC8) { run_step(c, *B(ARG(0) + 128), 0x08A26B30u, 5, 0x0888AAF0u); }
SFA_FUNC(0888AC70, step_0888AC70) { run_step(c, *B(ARG(0) + 92), 0x08A26B50u, 5, 0x0888AC98u); }
SFA_FUNC(08891DF0, step_08891DF0) { run_step(c, (uint32_t)S8(ARG(0) + 341), 0x08A26EF4u, 5, 0x08891E18u); }
SFA_FUNC(08893978, step_08893978) { run_step(c, *H(ARG(0) + 6), 0x08A27138u, 6, 0x088939A0u); }
SFA_FUNC(08897B18, step_08897B18) { run_step(c, *B(ARG(0) + 3), 0x08A2A000u, 5, 0x08897B40u); }
SFA_FUNC(08897B4C, step_08897B4C) { run_step(c, *B(ARG(0) + 4), 0x08A2A01Cu, 5, 0x08897B74u); }
SFA_FUNC(08897C30, step_08897C30) { run_step(c, *B(ARG(0) + 4), 0x08A2A02Cu, 5, 0x08897C58u); }
SFA_FUNC(08897DF8, step_08897DF8) { run_step(c, *B(ARG(0) + 4), 0x08A2A03Cu, 5, 0x08897E20u); }
SFA_FUNC(08897F00, step_08897F00) { run_step(c, *B(ARG(0) + 4), 0x08A2A04Cu, 5, 0x08897F28u); }
SFA_FUNC(088982D4, step_088982D4) { run_step(c, *B(ARG(0) + 4), 0x08A2A078u, 5, 0x088982FCu); }
SFA_FUNC(088991F0, step_088991F0) { run_step(c, *B(ARG(0) + 3), 0x08A2A850u, 5, 0x08899218u); }
SFA_FUNC(08899224, step_08899224) { run_step(c, *B(ARG(0) + 4), 0x08A2A86Cu, 5, 0x0889924Cu); }
SFA_FUNC(08899380, step_08899380) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A2A87Cu, 0x088993B0u, f_088215C4, NULL); }
SFA_FUNC(08899B38, step_08899B38) { run_step(c, *B(ARG(0) + 6), 0x08A2A8ECu, 6, 0x08899B60u); }
SFA_FUNC(08899E7C, step_08899E7C) { run_step(c, *B(ARG(0) + 6), 0x08A2A900u, 6, 0x08899EA4u); }
SFA_FUNC(0889A254, step_0889A254) { run_step(c, *B(ARG(0) + 6), 0x08A2A968u, 6, 0x0889A27Cu); }
SFA_FUNC(0889A4B4, step_0889A4B4) { run_step(c, *B(ARG(0) + 6), 0x08A2A97Cu, 6, 0x0889A4DCu); }
SFA_FUNC(0889A88C, step_0889A88C) { run_step(c, *B(ARG(0) + 6), 0x08A2A9B4u, 6, 0x0889A8B4u); }
SFA_FUNC(0889AB64, step_0889AB64) { run_step(c, *B(ARG(0) + 6), 0x08A2A9C8u, 6, 0x0889AB8Cu); }
SFA_FUNC(0889AE24, step_0889AE24) { run_step(c, *B(ARG(0) + 6), 0x08A2A9E4u, 6, 0x0889AE4Cu); }
SFA_FUNC(0889B128, step_0889B128) { run_step(c, *B(ARG(0) + 6), 0x08A2AA18u, 6, 0x0889B150u); }
SFA_FUNC(0889B510, step_0889B510) { run_step(c, *B(ARG(0) + 6), 0x08A2AA58u, 6, 0x0889B538u); }
SFA_FUNC(0889B6E8, step_0889B6E8) { run_step(c, *B(ARG(0) + 6), 0x08A2AA6Cu, 6, 0x0889B710u); }
SFA_FUNC(0889B8D8, step_0889B8D8) { run_step(c, *B(ARG(0) + 6), 0x08A2AA80u, 6, 0x0889B900u); }
SFA_FUNC(0889C018, step_0889C018) { run_step(c, *B(ARG(0) + 6), 0x08A2AAF4u, 6, 0x0889C040u); }
SFA_FUNC(0889C3A4, step_0889C3A4) { run_step(c, *B(ARG(0) + 6), 0x08A2AB38u, 6, 0x0889C3CCu); }
SFA_FUNC(0889C704, step_0889C704) { run_step(c, *B(ARG(0) + 6), 0x08A2AB54u, 6, 0x0889C72Cu); }
SFA_FUNC(0889CAC4, step_0889CAC4) { run_step(c, *B(ARG(0) + 6), 0x08A2AB70u, 6, 0x0889CAECu); }
SFA_FUNC(0889D244, step_0889D244) { run_step(c, *B(ARG(0) + 3), 0x08A2AB90u, 5, 0x0889D26Cu); }
SFA_FUNC(0889D278, step_0889D278) { run_step(c, *B(ARG(0) + 4), 0x08A2ABB8u, 5, 0x0889D2A0u); }
SFA_FUNC(0889DDFC, step_0889DDFC) { run_step(c, *B(ARG(0) + 3), 0x08A2AF80u, 5, 0x0889DE24u); }
SFA_FUNC(0889DE30, step_0889DE30) { run_step(c, *B(ARG(0) + 4), 0x08A2AFA0u, 5, 0x0889DE58u); }
SFA_FUNC(0889DFC0, step_0889DFC0) { run_step(c, *B(ARG(0) + 5), 0x08A2B044u, 5, 0x0889DFE8u); }
SFA_FUNC(0889E77C, step_0889E77C) { run_step(c, *B(ARG(0) + 4), 0x08A2B110u, 5, 0x0889E7A4u); }
SFA_FUNC(0889E9C4, step_0889E9C4) { run_step(c, *B(ARG(0) + 4), 0x08A2B12Cu, 5, 0x0889E9ECu); }
SFA_FUNC(0889EAF8, step_0889EAF8) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A2B13Cu, 0x0889EB28u, f_088215C4, NULL); }
SFA_FUNC(0889EC58, step_0889EC58) { run_step(c, *B(ARG(0) + 4), 0x08A2B148u, 5, 0x0889EC80u); }
SFA_FUNC(0889F0A8, step_0889F0A8) { run_step(c, *B(ARG(0) + 4), 0x08A2B170u, 5, 0x0889F0D0u); }
SFA_FUNC(0889F20C, step_0889F20C) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A2B184u, 0x0889F23Cu, f_088215C4, NULL); }
SFA_FUNC(0889F494, step_0889F494) { run_step(c, *B(ARG(0) + 4), 0x08A2B1E4u, 5, 0x0889F4BCu); }
SFA_FUNC(0889F724, step_0889F724) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A2B2ACu, 0x0889F754u, f_088215C4, NULL); }
SFA_FUNC(0889F8F0, step_0889F8F0) { run_step(c, *B(ARG(0) + 4), 0x08A2B2B8u, 5, 0x0889F918u); }
SFA_FUNC(0889FD58, step_0889FD58) { run_step_with(c, *B(ARG(0) + 3), 0x08A2B2F0u, *W(ARG(0) + 88), 0x0889FD84u); }
SFA_FUNC(0889FED8, step_0889FED8) { run_step(c, *B(ARG(0) + 4), 0x08A2B31Cu, 6, 0x0889FF00u); }
SFA_FUNC(088A0188, step_088A0188) { run_step(c, *B(ARG(0) + 4), 0x08A2B32Cu, 6, 0x088A01B0u); }
SFA_FUNC(088A02B8, step_088A02B8) { run_step(c, *B(ARG(0) + 4), 0x08A2B33Cu, 6, 0x088A02E0u); }
SFA_FUNC(088A03E8, step_088A03E8) { run_step(c, *B(ARG(0) + 4), 0x08A2B34Cu, 6, 0x088A0410u); }
SFA_FUNC(088A262C, step_088A262C) { run_step(c, *B(ARG(0) + 5), 0x08A2B840u, 7, 0x088A2654u); }
SFA_FUNC(088A99A8, step_088A99A8) { run_step(c, *B(ARG(0) + 8), 0x08A2C5ACu, 5, 0x088A99D0u); }
SFA_FUNC(088A99DC, step_088A99DC) { run_step(c, *B(ARG(0) + 9), 0x08A2C5B4u, 5, 0x088A9A04u); }
SFA_FUNC(088A9A7C, step_088A9A7C) { run_step(c, *B(ARG(0) + 9), 0x08A2C5C4u, 5, 0x088A9AA4u); }
SFA_FUNC(088A9BAC, step_088A9BAC) { run_step(c, *B(ARG(0) + 9), 0x08A2C5ECu, 5, 0x088A9BD4u); }
SFA_FUNC(088A9F90, step_088A9F90) { run_step(c, *B(ARG(0) + 9), 0x08A2C610u, 5, 0x088A9FB8u); }
SFA_FUNC(088AA468, step_088AA468) { run_step(c, *B(ARG(0) + 9), 0x08A2C64Cu, 5, 0x088AA490u); }
SFA_FUNC(088AAA64, step_088AAA64) { run_step(c, *B(ARG(0) + 8), 0x08A2C6A8u, 5, 0x088AAA8Cu); }
SFA_FUNC(088AAA98, step_088AAA98) { run_step(c, *B(ARG(0) + 9), 0x08A2C6B0u, 5, 0x088AAAC0u); }
SFA_FUNC(088AAE60, step_088AAE60) { run_step(c, *B(ARG(0) + 8), 0x08A2C6DCu, 5, 0x088AAE88u); }
SFA_FUNC(088AAE94, step_088AAE94) { run_step(c, *B(ARG(0) + 9), 0x08A2C6E4u, 5, 0x088AAEBCu); }
SFA_FUNC(088AB224, step_088AB224) { run_step(c, *B(ARG(0) + 8), 0x08A2C708u, 5, 0x088AB24Cu); }
SFA_FUNC(088AB258, step_088AB258) { run_step(c, *B(ARG(0) + 9), 0x08A2C710u, 5, 0x088AB280u); }
SFA_FUNC(088AB3EC, step_088AB3EC) { run_step(c, *B(ARG(0) + 9), 0x08A2C718u, 5, 0x088AB414u); }
SFA_FUNC(088AB474, step_088AB474) { run_step(c, *B(ARG(0) + 17), 0x08A2C728u, 5, 0x088AB49Cu); }
SFA_FUNC(088AB7D0, step_088AB7D0) { run_step(c, *B(ARG(0) + 17), 0x08A2C740u, 5, 0x088AB7F8u); }
SFA_FUNC(088ABE54, step_088ABE54) { run_step(c, *B(ARG(0) + 9), 0x08A2C770u, 5, 0x088ABE7Cu); }
SFA_FUNC(088ABFD4, step_088ABFD4) { run_step(c, *B(ARG(0) + 13), 0x08A2C778u, 5, 0x088ABFFCu); }
SFA_FUNC(088AC05C, step_088AC05C) { run_step(c, *B(ARG(0) + 9), 0x08A2C788u, 5, 0x088AC084u); }
SFA_FUNC(088AC0A0, step_088AC0A0) { run_step(c, *B(ARG(0) + 9), 0x08A2C790u, 5, 0x088AC0C8u); }
SFA_FUNC(088ACDCC, step_088ACDCC) { run_step(c, *B(ARG(0) + 4), 0x08A2CB50u, 5, 0x088ACDF4u); }
SFA_FUNC(088AD150, step_088AD150) { run_step_then(c, ARG(0), *B(ARG(0) + 3), 0x08A2CC20u, 0x088AD180u, f_088AD42C, f_088AD538); }
SFA_FUNC(088AD1A0, step_088AD1A0) { run_step(c, *B(ARG(0) + 5), 0x08A2CC38u, 5, 0x088AD1C8u); }
SFA_FUNC(088AD21C, step_088AD21C) { run_step(c, *B(ARG(0) + 5), 0x08A2CC40u, 5, 0x088AD244u); }
SFA_FUNC(088AD2D8, step_088AD2D8) { run_step(c, *B(ARG(0) + 3), 0x08A2CC48u, 5, 0x088AD300u); }
SFA_FUNC(088AD42C, step_088AD42C) { run_step(c, *B(ARG(0) + 3), 0x08A2CC88u, 5, 0x088AD454u); }
SFA_FUNC(088AD71C, step_088AD71C) { run_step(c, *B(ARG(0) + 3), 0x08A2D064u, 5, 0x088AD744u); }
SFA_FUNC(088AD750, step_088AD750) { run_step(c, *B(ARG(0) + 4), 0x08A2D06Cu, 5, 0x088AD778u); }
SFA_FUNC(088AD868, step_088AD868) { run_step(c, *B(ARG(0) + 4), 0x08A2D07Cu, 5, 0x088AD890u); }
SFA_FUNC(088AD9EC, step_088AD9EC) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A2D0A4u, 0x088ADA1Cu, f_088ADB28, f_088ADC44); }
SFA_FUNC(088ADCEC, step_088ADCEC) { run_step(c, *B(ARG(0) + 3), 0x08A2E0B0u, 5, 0x088ADD14u); }
SFA_FUNC(088ADD20, step_088ADD20) { run_step(c, *B(ARG(0) + 4), 0x08A2E0D0u, 5, 0x088ADD48u); }
SFA_FUNC(088ADE58, step_088ADE58) { run_step(c, *B(ARG(0) + 5), 0x08A2E0E0u, 5, 0x088ADE80u); }
SFA_FUNC(088ADEB8, step_088ADEB8) { run_step_with(c, *B(ARG(0) + 4), 0x08A2E0E8u, *W(ARG(0) + 88), 0x088ADEE4u); }
SFA_FUNC(088ADF28, step_088ADF28) { run_step_with(c, *B(ARG(0) + 4), 0x08A2E0F8u, *W(ARG(0) + 88), 0x088ADF54u); }
SFA_FUNC(088ADF7C, step_088ADF7C) { run_step_with(c, *B(ARG(0) + 4), 0x08A2E108u, *W(ARG(0) + 88), 0x088ADFA8u); }
SFA_FUNC(088AE1B8, step_088AE1B8) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A2E148u, 0x088AE1E8u, f_088AE240, NULL); }
SFA_FUNC(088AE968, step_088AE968) { run_step(c, *B(ARG(0) + 4), 0x08A2E5D4u, 5, 0x088AE990u); }
SFA_FUNC(088AECF0, step_088AECF0) { run_step(c, *B(ARG(0) + 4), 0x08A2EA00u, 5, 0x088AED18u); }
SFA_FUNC(088AF194, step_088AF194) { run_step(c, *B(ARG(0) + 4), 0x08A2EA9Cu, 5, 0x088AF1BCu); }
SFA_FUNC(088AF378, step_088AF378) { run_step(c, *B(ARG(0) + 4), 0x08A2ED78u, 5, 0x088AF3A0u); }
SFA_FUNC(088AF3AC, step_088AF3AC) { run_step(c, *B(ARG(0) + 3), 0x08A2ED88u, 5, 0x088AF3D4u); }
SFA_FUNC(088AFAFC, step_088AFAFC) { run_step(c, *B(ARG(0) + 3), 0x08A2EDB4u, 5, 0x088AFB24u); }
SFA_FUNC(088B0288, step_088B0288) { run_step(c, *B(ARG(0) + 10), 0x08A2F244u, 5, 0x088B02B0u); }
SFA_FUNC(088B038C, step_088B038C) { run_step(c, *B(ARG(0) + 4), 0x08A2F25Cu, 5, 0x088B03B4u); }
SFA_FUNC(088B0474, step_088B0474) { run_step(c, *B(ARG(0) + 10), 0x08A2F26Cu, 5, 0x088B049Cu); }
SFA_FUNC(088B055C, step_088B055C) { run_step(c, *B(ARG(0) + 4), 0x08A2F284u, 5, 0x088B0584u); }
SFA_FUNC(088B0650, step_088B0650) { run_step(c, *B(ARG(0) + 10), 0x08A2F294u, 5, 0x088B0678u); }
SFA_FUNC(088B080C, step_088B080C) { run_step(c, *B(ARG(0) + 4), 0x08A2F2B4u, 5, 0x088B0834u); }
SFA_FUNC(088B08C4, step_088B08C4) { run_step(c, *B(ARG(0) + 5), 0x08A2F2C4u, 5, 0x088B08ECu); }
SFA_FUNC(088B0B64, step_088B0B64) { run_step(c, *B(ARG(0) + 3), 0x08A2FB90u, 5, 0x088B0B8Cu); }
SFA_FUNC(088B0B98, step_088B0B98) { run_step(c, *B(ARG(0) + 4), 0x08A2FBA8u, 5, 0x088B0BC0u); }
SFA_FUNC(088B0DB0, step_088B0DB0) { run_step(c, *B(ARG(0) + 4), 0x08A2FBD0u, 5, 0x088B0DD8u); }
SFA_FUNC(088B0EF4, step_088B0EF4) { run_step(c, *B(ARG(0) + 4), 0x08A2FBECu, 5, 0x088B0F1Cu); }
SFA_FUNC(088B1044, step_088B1044) { run_step(c, *B(ARG(0) + 4), 0x08A2FC14u, 5, 0x088B106Cu); }
SFA_FUNC(088B11F8, step_088B11F8) { run_step(c, *B(ARG(0) + 3), 0x08A301CCu, 5, 0x088B1220u); }
SFA_FUNC(088B122C, step_088B122C) { run_step(c, *B(ARG(0) + 4), 0x08A301E8u, 5, 0x088B1254u); }
SFA_FUNC(088B1340, step_088B1340) { run_step(c, *B(ARG(0) + 4), 0x08A30200u, 5, 0x088B1368u); }
SFA_FUNC(088B140C, step_088B140C) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A30210u, 0x088B143Cu, f_088B1D10, NULL); }
SFA_FUNC(088B14A4, step_088B14A4) { run_step(c, *B(ARG(0) + 4), 0x08A30218u, 5, 0x088B14CCu); }
SFA_FUNC(088B15C0, step_088B15C0) { run_step(c, *B(ARG(0) + 4), 0x08A30228u, 5, 0x088B15E8u); }
SFA_FUNC(088B1B80, step_088B1B80) { run_step(c, *B(ARG(0) + 4), 0x08A302B4u, 5, 0x088B1BA8u); }
SFA_FUNC(088B1DE0, step_088B1DE0) { run_step_with(c, *B(ARG(0) + 4), 0x08A30320u, *W(ARG(0) + 88), 0x088B1E0Cu); }
SFA_FUNC(088B209C, step_088B209C) { run_step(c, *B(ARG(0) + 128), 0x08A35260u, 5, 0x088B20C4u); }
SFA_FUNC(088B20D0, step_088B20D0) { run_step(c, *B(ARG(0) + 92), 0x08A35270u, 5, 0x088B20F8u); }
SFA_FUNC(088B2600, step_088B2600) { run_step(c, *B(ARG(0) + 92), 0x08A352D8u, 5, 0x088B2628u); }
SFA_FUNC(088B26D8, step_088B26D8) { run_step(c, *B(ARG(0) + 129), 0x08A35320u, 5, 0x088B2700u); }
SFA_FUNC(088B27CC, step_088B27CC) { run_step(c, *B(ARG(0) + 129), 0x08A35328u, 5, 0x088B27F4u); }
SFA_FUNC(088B3110, step_088B3110) { run_step(c, *B(ARG(0) + 2), 0x08A36F1Cu, 5, 0x088B3138u); }
SFA_FUNC(088B3698, step_088B3698) { run_step(c, *B(ARG(0) + 2), 0x08A36F38u, 5, 0x088B36C0u); }
SFA_FUNC(088B3E1C, step_088B3E1C) { run_step(c, *B(ARG(0) + 10), 0x08A37350u, 5, 0x088B3E44u); }
SFA_FUNC(088B3E50, step_088B3E50) { run_step(c, *B(ARG(0) + 4), 0x08A37360u, 5, 0x088B3E78u); }
SFA_FUNC(088B3FE0, step_088B3FE0) { run_step(c, *B(ARG(0) + 4), 0x08A37380u, 5, 0x088B4008u); }
SFA_FUNC(088B4140, step_088B4140) { run_step(c, (uint32_t)S8(ARG(0) + 78), 0x08A373B0u, 5, 0x088B4168u); }
SFA_FUNC(088B45B0, step_088B45B0) { run_step(c, *B(ARG(0) + 10), 0x08A374C0u, 5, 0x088B45D8u); }
SFA_FUNC(088B45E4, step_088B45E4) { run_step(c, *B(ARG(0) + 4), 0x08A374D0u, 5, 0x088B460Cu); }
SFA_FUNC(088B4750, step_088B4750) { run_step(c, *B(ARG(0) + 10), 0x08A374F0u, 5, 0x088B4778u); }
SFA_FUNC(088B4784, step_088B4784) { run_step(c, *B(ARG(0) + 4), 0x08A37500u, 5, 0x088B47ACu); }
SFA_FUNC(088B4844, step_088B4844) { run_step(c, *B(ARG(0) + 5), 0x08A37510u, 5, 0x088B486Cu); }
SFA_FUNC(088B4B1C, step_088B4B1C) { run_step(c, *B(ARG(0) + 4), 0x08A37530u, 5, 0x088B4B44u); }
SFA_FUNC(088B4B50, step_088B4B50) { run_step(c, *B(ARG(0) + 5), 0x08A37540u, 5, 0x088B4B78u); }
SFA_FUNC(088B4D38, step_088B4D38) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A37604u, 0x088B4D68u, f_088B4EBC, f_08821424); }
SFA_FUNC(088B5040, step_088B5040) { run_step(c, *B(ARG(0) + 4), 0x08A37610u, 5, 0x088B5068u); }
SFA_FUNC(088B51A4, step_088B51A4) { run_step(c, *B(ARG(0) + 5), 0x08A37620u, 5, 0x088B51CCu); }
SFA_FUNC(088B58A4, step_088B58A4) { run_step(c, *B(ARG(0) + 4), 0x08A377A8u, 5, 0x088B58CCu); }
SFA_FUNC(088B5A6C, step_088B5A6C) { run_step(c, *B(ARG(0) + 128), 0x08A377B8u, 5, 0x088B5A94u); }
SFA_FUNC(088BB4A8, step_088BB4A8) { run_step(c, *B(ARG(0) + 3), 0x08A38114u, 5, 0x088BB4D0u); }
SFA_FUNC(088BB4DC, step_088BB4DC) { run_step(c, *B(ARG(0) + 4), 0x08A38130u, 5, 0x088BB504u); }
SFA_FUNC(088BB5E8, step_088BB5E8) { run_step(c, *B(ARG(0) + 4), 0x08A3813Cu, 5, 0x088BB610u); }
SFA_FUNC(088BB6F4, step_088BB6F4) { run_step(c, *B(ARG(0) + 4), 0x08A38148u, 5, 0x088BB71Cu); }
SFA_FUNC(088BB7EC, step_088BB7EC) { run_step(c, *B(ARG(0) + 4), 0x08A38180u, 5, 0x088BB814u); }
SFA_FUNC(088BB908, step_088BB908) { run_step(c, *B(ARG(0) + 4), 0x08A3818Cu, 5, 0x088BB930u); }
SFA_FUNC(088BBE64, step_088BBE64) { run_step(c, *B(ARG(0) + 128), 0x08A381D8u, 5, 0x088BBE8Cu); }
SFA_FUNC(088BC010, step_088BC010) { run_step(c, *H(ARG(0) + 6), 0x08A381FCu, 5, 0x088BC038u); }
SFA_FUNC(088BC670, step_088BC670) { run_step(c, *B(ARG(0) + 4), 0x08A3AF30u, 5, 0x088BC698u); }
SFA_FUNC(088BC7B4, step_088BC7B4) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A3AF38u, 0x088BC7E4u, f_088215C4, NULL); }
SFA_FUNC(088BC8FC, step_088BC8FC) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A3AF40u, 0x088BC92Cu, f_088215C4, NULL); }
SFA_FUNC(088BCA98, step_088BCA98) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A3AF48u, 0x088BCAC8u, f_08821424, NULL); }
SFA_FUNC(088BCB54, step_088BCB54) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A3AF50u, 0x088BCB84u, f_08821424, NULL); }
SFA_FUNC(088BCDA4, step_088BCDA4) { run_step(c, *B(ARG(0) + 4), 0x08A3AF60u, 5, 0x088BCDCCu); }
SFA_FUNC(088BCF78, step_088BCF78) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A3AF70u, 0x088BCFA8u, f_088215C4, NULL); }
SFA_FUNC(088BD124, step_088BD124) { run_step(c, *B(ARG(0) + 4), 0x08A3AF7Cu, 5, 0x088BD14Cu); }
SFA_FUNC(088CE800, step_088CE800) { run_step(c, *B(ARG(0) + 4), 0x08A3C9CCu, 5, 0x088CE828u); }
SFA_FUNC(088CE948, step_088CE948) { run_step(c, *B(ARG(0) + 4), 0x08A3C9F4u, 5, 0x088CE970u); }
SFA_FUNC(088CEA00, step_088CEA00) { run_step(c, *B(ARG(0) + 4), 0x08A3CA04u, 5, 0x088CEA28u); }
SFA_FUNC(088CECF8, step_088CECF8) { run_step(c, *B(ARG(0) + 4), 0x08A3CA24u, 5, 0x088CED20u); }
SFA_FUNC(088CEDD0, step_088CEDD0) { run_step(c, *B(ARG(0) + 4), 0x08A3CA34u, 5, 0x088CEDF8u); }
SFA_FUNC(088CF564, step_088CF564) { run_step(c, *B(ARG(0) + 128), 0x08A3CA6Cu, 5, 0x088CF58Cu); }
SFA_FUNC(088D067C, step_088D067C) { run_step(c, *B(ARG(0) + 4), 0x08A3CB10u, 5, 0x088D06A4u); }
SFA_FUNC(088D0974, step_088D0974) { run_step(c, *B(ARG(0) + 4), 0x08A3CD38u, 5, 0x088D099Cu); }
SFA_FUNC(088D42BC, step_088D42BC) { run_step(c, *H(ARG(0) + 2), 0x08A3E890u, 6, 0x088D42E4u); }
SFA_FUNC(088E2F48, step_088E2F48) { run_step(c, *H(ARG(1) + 0xD6), 0x08A3EBACu, 6, 0x088E2F74u); }
SFA_FUNC(088EAF0C, step_088EAF0C) { run_step(c, *B(ARG(0) + 128), 0x08A3F4C0u, 5, 0x088EAF34u); }
SFA_FUNC(088EB304, step_088EB304) { run_step(c, *B(ARG(0) + 128), 0x08A3F4E4u, 5, 0x088EB32Cu); }
SFA_FUNC(088EB67C, step_088EB67C) { run_step(c, *B(ARG(0) + 128), 0x08A3F6B4u, 5, 0x088EB6A4u); }
SFA_FUNC(088EB6B0, step_088EB6B0) { run_step(c, *B(ARG(0) + 129), 0x08A3F6C4u, 5, 0x088EB6D8u); }
SFA_FUNC(088EBEC4, step_088EBEC4) { run_step(c, *B(ARG(0) + 4), 0x08A3F788u, 5, 0x088EBEECu); }
SFA_FUNC(088ED7C8, step_088ED7C8) { run_step(c, *B(ARG(0) + 6), 0x08A439B0u, 5, 0x088ED7F0u); }
SFA_FUNC(088EDBE0, step_088EDBE0) { run_step(c, *B(ARG(0) + 6), 0x08A439E8u, 5, 0x088EDC08u); }
SFA_FUNC(088EF3D0, step_088EF3D0) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A43A38u, 5, 0x088EF3F8u); }
SFA_FUNC(088EF4B8, step_088EF4B8) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A43A68u, 5, 0x088EF4E0u); }
SFA_FUNC(088EF818, step_088EF818) { run_step(c, *B(ARG(0) + 7), 0x08A43AC8u, 5, 0x088EF840u); }
SFA_FUNC(088EF988, step_088EF988) { run_step(c, *B(ARG(0) + 7), 0x08A43AD4u, 5, 0x088EF9B0u); }
SFA_FUNC(088EFF88, step_088EFF88) { run_step(c, *B(ARG(0) + 7), 0x08A43B20u, 5, 0x088EFFB0u); }
SFA_FUNC(088F0890, step_088F0890) { run_step(c, *B(ARG(0) + 7), 0x08A43B74u, 5, 0x088F08B8u); }
SFA_FUNC(088F1308, step_088F1308) { run_step(c, *B(ARG(0) + 4), 0x08A43BC8u, 5, 0x088F1330u); }
SFA_FUNC(088F14D8, step_088F14D8) { run_step(c, *B(ARG(0) + 5), 0x08A43C30u, 5, 0x088F1500u); }
SFA_FUNC(088F5B18, step_088F5B18) { run_step_with(c, *B(ARG(0) + 4), 0x08A45628u, *W(ARG(0) + 88), 0x088F5B44u); }
SFA_FUNC(088F7E38, step_088F7E38) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A49640u, 5, 0x088F7E60u); }
SFA_FUNC(088F802C, step_088F802C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A49680u, 5, 0x088F8054u); }
SFA_FUNC(088F8348, step_088F8348) { run_step(c, *B(ARG(0) + 7), 0x08A496F0u, 5, 0x088F8370u); }
SFA_FUNC(088F9534, step_088F9534) { run_step(c, *B(ARG(0) + 7), 0x08A497ACu, 5, 0x088F955Cu); }
SFA_FUNC(088FBE18, step_088FBE18) { run_step(c, *B(ARG(0) + 4), 0x08A4990Cu, 5, 0x088FBE40u); }
SFA_FUNC(088FC490, step_088FC490) { run_step_with(c, *B(ARG(0) + 4), 0x08A4994Cu, *W(ARG(0) + 88), 0x088FC4BCu); }
SFA_FUNC(089056E4, step_089056E4) { run_step(c, *B(ARG(0) + 7), 0x08A53828u, 5, 0x0890570Cu); }
SFA_FUNC(08905B90, step_08905B90) { run_step(c, (uint32_t)S8(ARG(0) + 192), 0x08A5386Cu, 5, 0x08905BB8u); }
SFA_FUNC(08905E14, step_08905E14) { *B(ARG(0) + 696) = 1; run_step(c, *B(ARG(0) + 7), 0x08A53890u, 5, 0x08905E44u); }
SFA_FUNC(08906824, step_08906824) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A538DCu, 5, 0x0890684Cu); }
SFA_FUNC(089068DC, step_089068DC) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A53904u, 5, 0x08906904u); }
SFA_FUNC(08906910, step_08906910) { run_step(c, *B(ARG(0) + 7), 0x08A5392Cu, 5, 0x08906938u); }
SFA_FUNC(08906DA4, step_08906DA4) { run_step(c, *B(ARG(0) + 7), 0x08A539B8u, 5, 0x08906DCCu); }
SFA_FUNC(0890878C, step_0890878C) { run_step(c, (uint32_t)S8(ARG(0) + 692), 0x08A53B60u, 5, 0x089087B4u); }
SFA_FUNC(08908800, step_08908800) { run_step(c, *B(ARG(0) + 7), 0x08A53B9Cu, 5, 0x08908828u); }
SFA_FUNC(08908A48, step_08908A48) { run_step(c, *B(ARG(0) + 7), 0x08A53BCCu, 5, 0x08908A70u); }
SFA_FUNC(08908C4C, step_08908C4C) { run_step_with(c, *B(ARG(0) + 4), 0x08A53BE4u, *W(ARG(0) + 88), 0x08908C78u); }
SFA_FUNC(08908DC0, step_08908DC0) { run_step(c, *B(ARG(0) + 4), 0x08A53BF4u, 5, 0x08908DE8u); }
SFA_FUNC(089091D8, step_089091D8) { run_step(c, (uint32_t)S8(ARG(0) + 194), 0x08A58268u, 5, 0x08909200u); }
SFA_FUNC(08909F68, step_08909F68) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A5827Cu, 5, 0x08909F90u); }
SFA_FUNC(0890A0C4, step_0890A0C4) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A582B4u, 5, 0x0890A0ECu); }
SFA_FUNC(0890A0F8, step_0890A0F8) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A582ECu, 0x0890A128u, f_0886DDCC, NULL); }
SFA_FUNC(0890B888, step_0890B888) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A58400u, 0x0890B8B8u, f_0886DDCC, NULL); }
SFA_FUNC(0890D258, step_0890D258) { run_step(c, *B(ARG(0) + 4), 0x08A584B0u, 5, 0x0890D280u); }
SFA_FUNC(089104C4, step_089104C4) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A5AD24u, 5, 0x089104ECu); }
SFA_FUNC(08910588, step_08910588) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A5AD50u, 5, 0x089105B0u); }
SFA_FUNC(08911590, step_08911590) { run_step(c, *B(ARG(0) + 7), 0x08A5AE14u, 5, 0x089115B8u); }
SFA_FUNC(08913060, step_08913060) { run_step_with(c, *B(ARG(0) + 4), 0x08A5AF58u, *W(ARG(0) + 88), 0x0891308Cu); }
SFA_FUNC(08929C48, step_08929C48) { run_step(c, *B(ARG(0) + 7), 0x08A6BD14u, 5, 0x08929C70u); }
SFA_FUNC(0892AE38, step_0892AE38) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A6BD3Cu, 5, 0x0892AE60u); }
SFA_FUNC(0892AEEC, step_0892AEEC) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A6BD78u, 5, 0x0892AF14u); }
SFA_FUNC(0892AF20, step_0892AF20) { run_step(c, *B(ARG(0) + 7), 0x08A6BDB4u, 5, 0x0892AF48u); }
SFA_FUNC(0892B1D8, step_0892B1D8) { run_step(c, *B(ARG(0) + 7), 0x08A6BDC8u, 5, 0x0892B200u); }
SFA_FUNC(0892B498, step_0892B498) { run_step(c, *B(ARG(0) + 7), 0x08A6BDD4u, 5, 0x0892B4C0u); }
SFA_FUNC(0892EB6C, step_0892EB6C) { run_step(c, *B(ARG(0) + 4), 0x08A6BF54u, 5, 0x0892EB94u); }
SFA_FUNC(0892ECD0, step_0892ECD0) { run_step(c, *B(ARG(0) + 5), 0x08A6BF64u, 5, 0x0892ECF8u); }
SFA_FUNC(0892EF80, step_0892EF80) { run_step_with(c, *B(ARG(0) + 4), 0x08A6BF78u, *W(ARG(0) + 88), 0x0892EFACu); }
SFA_FUNC(0892F580, step_0892F580) { run_step(c, *B(ARG(0) + 7), 0x08A6DA54u, 5, 0x0892F5A8u); }
SFA_FUNC(0893339C, step_0893339C) { run_step_with(c, *B(ARG(0) + 4), 0x08A6DD2Cu, *W(ARG(0) + 88), 0x089333C8u); }
SFA_FUNC(0895CD24, step_0895CD24) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A85984u, 5, 0x0895CD4Cu); }
SFA_FUNC(0895CE40, step_0895CE40) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A859B8u, 5, 0x0895CE68u); }
SFA_FUNC(0895D8A0, step_0895D8A0) { run_step(c, *B(ARG(0) + 7), 0x08A85A60u, 5, 0x0895D8C8u); }
SFA_FUNC(0895DAAC, step_0895DAAC) { run_step(c, *B(ARG(0) + 7), 0x08A85AA0u, 5, 0x0895DAD4u); }
SFA_FUNC(0895E42C, step_0895E42C) { run_step(c, (uint32_t)S8(ARG(0) + 196), 0x08A85B4Cu, 5, 0x0895E454u); }
SFA_FUNC(089610B0, step_089610B0) { run_step(c, (uint32_t)S8(ARG(0) + 692), 0x08A85E74u, 5, 0x089610D8u); }
SFA_FUNC(08961154, step_08961154) { run_step(c, *B(ARG(0) + 7), 0x08A85EC0u, 5, 0x0896117Cu); }
SFA_FUNC(089615F8, step_089615F8) { run_step(c, *B(ARG(0) + 4), 0x08A85EECu, 5, 0x08961620u); }
SFA_FUNC(08961778, step_08961778) { run_step(c, *B(ARG(0) + 5), 0x08A85EFCu, 5, 0x089617A0u); }
SFA_FUNC(08961910, step_08961910) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A85F08u, 0x08961940u, f_088215C4, NULL); }
SFA_FUNC(08966C60, step_08966C60) { run_step(c, (uint32_t)S8(ARG(0) + 194), 0x08A8B784u, 5, 0x08966C88u); }
SFA_FUNC(089690E4, step_089690E4) { run_step(c, *B(ARG(0) + 7), 0x08A8B950u, 5, 0x0896910Cu); }
SFA_FUNC(0896A3F0, step_0896A3F0) { run_step(c, *B(ARG(0) + 4), 0x08A8B9E4u, 5, 0x0896A418u); }
SFA_FUNC(089836E0, step_089836E0) { run_step(c, (uint32_t)S8(ARG(0) + 194), 0x08A944BCu, 5, 0x08983708u); }
SFA_FUNC(089845D0, step_089845D0) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A944E4u, 5, 0x089845F8u); }
SFA_FUNC(08984740, step_08984740) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A94524u, 5, 0x08984768u); }
SFA_FUNC(08984A7C, step_08984A7C) { run_step(c, *B(ARG(0) + 7), 0x08A94564u, 5, 0x08984AA4u); }
SFA_FUNC(08994A90, step_08994A90) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A98654u, 5, 0x08994AB8u); }
SFA_FUNC(08994C34, step_08994C34) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A986ACu, 5, 0x08994C5Cu); }
SFA_FUNC(08994DB0, step_08994DB0) { run_step(c, *B(ARG(0) + 7), 0x08A98704u, 5, 0x08994DD8u); }
SFA_FUNC(08995198, step_08995198) { run_step(c, *B(ARG(0) + 7), 0x08A98750u, 5, 0x089951C0u); }
SFA_FUNC(089969B4, step_089969B4) { run_step(c, *B(ARG(0) + 7), 0x08A98924u, 5, 0x089969DCu); }
SFA_FUNC(089A375C, step_089A375C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A9D4ECu, 5, 0x089A3784u); }
SFA_FUNC(089A3810, step_089A3810) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A9D518u, 5, 0x089A3838u); }
SFA_FUNC(089A3AB8, step_089A3AB8) { run_step(c, *B(ARG(0) + 7), 0x08A9D550u, 5, 0x089A3AE0u); }
SFA_FUNC(089A3E28, step_089A3E28) { run_step(c, *B(ARG(0) + 7), 0x08A9D5D0u, 5, 0x089A3E50u); }
SFA_FUNC(089A41A4, step_089A41A4) { run_step(c, *B(ARG(0) + 7), 0x08A9D61Cu, 5, 0x089A41CCu); }
SFA_FUNC(089A5374, step_089A5374) { run_step(c, *B(ARG(0) + 4), 0x08A9D760u, 5, 0x089A539Cu); }
SFA_FUNC(089A5490, step_089A5490) { run_step(c, *B(ARG(0) + 5), 0x08A9D77Cu, 5, 0x089A54B8u); }
/* The ending's steps: the handler gets the ending's state (0x09358BE0) as its second argument, in a1, and
   is left in a2 (the table is not kept). */
static void step_with_second(Cpu *c, gaddr table, uint32_t index, uint32_t second, uint32_t back) {
    gaddr handler = *W(table + index * 4u);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = second; c->r[6] = handler;
    c->r[31] = back;
    rt_call_indirect(c, handler);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089CF384, step_089CF384) { step_with_second(c, 0x08AB632Cu, *B(ARG(0) + 4), 0x09358BE0u, 0x089CF3B0u); }
SFA_FUNC(089CF674, step_089CF674) { run_step(c, *B(ARG(0) + 3), 0x08AB6358u, 6, 0x089CF69Cu); }
SFA_FUNC(089DA5DC, step_089DA5DC) { run_step(c, *B(ARG(0) + 3), 0x08AB6AA8u, 6, 0x089DA604u); }
SFA_FUNC(089DDE90, step_089DDE90) { run_step(c, *B(ARG(0) + 4), 0x08AB749Cu, 5, 0x089DDEB8u); }
SFA_FUNC(089DE28C, step_089DE28C) { run_step(c, *H(ARG(0) + 2), 0x08AB7694u, 7, 0x089DE2B4u); }
SFA_FUNC(089DE650, step_089DE650) { run_step(c, (uint32_t)S8(ARG(0) + 32), 0x08AB76A4u, 5, 0x089DE678u); }
SFA_FUNC(089DE6BC, step_089DE6BC) { run_step(c, (uint32_t)S8(ARG(0) + 36), 0x08AB76ACu, 5, 0x089DE6E4u); }
SFA_FUNC(089DE754, step_089DE754) { run_step(c, (uint32_t)S8(ARG(0) + 40), 0x08AB76B4u, 5, 0x089DE77Cu); }


/* (obj): its +96 and +74 swapped (+96 takes the signed byte, +74 the word cut to a byte), and its
   +100 and +28 swapped. Two copies. */
static void swap_96_74_100_28(Cpu *c) {
    gaddr o = ARG(0);
    c->r[5] = *W(o + 96);
    c->r[6] = (uint32_t)S8(o + 74);
    c->r[7] = *W(o + 100);
    *W(o + 96) = c->r[6];
    c->r[6] = *W(o + 28);
    *B(o + 74) = (uint8_t)c->r[5];
    *W(o + 100) = c->r[6];
    *W(o + 28) = c->r[7];
}

/* (fighter): 1 when its +386 passes (`any_set`: is clear; otherwise: is not above zero) and its
   +366 is at least `least`, else 0 (a1 and a0 left as the original leaves them). */
static void fighter_ready(Cpu *c, int any_set, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    if (any_set ? c->r[5] != 0 : (int32_t)c->r[5] > 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}

static void fighter_not_1_at(Cpu *c, int32_t least) {
    gaddr f = ARG(0);
    c->r[5] = (uint32_t)S8(f + 386);
    c->r[6] = 1; c->r[2] = 0;
    if (c->r[5] == 1) return;
    ARG(0) = (int32_t)S16(f + 366) < least;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): 1 when its +600 is set, +386 is clear and +366 is at least 144, else 0. Two copies. */
static void fighter_600_ready_144(Cpu *c) {
    gaddr f = ARG(0);
    c->r[5] = *W(f + 600);
    c->r[2] = 0;
    if (c->r[5] == 0) return;
    c->r[5] = (uint32_t)S8(f + 386);
    if (c->r[5] != 0) return;
    ARG(0) = (int32_t)S16(f + 366) < 144;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (a0, fighter): the handler for the fighter's +255 (signed) from one of six tables at 0x08A22028 +
   0x1C n, called (0x20 frame; the handler left in a2, the table in a3). */
static void step_by_255(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[7] = table;
    c->r[6] = *W(((uint32_t)S8(ARG(1) + 255) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, c->r[6]);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 1 when its +386 is clear and its +366 is at least 48, else 0. */
SFA_FUNC(0892AEC0, fighter_ready_48_a) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(f + 366);
    c->r[2] = (int32_t)ARG(0) >= 48;
}

SFA_FUNC(088B07E8, obj_swap_a) { swap_96_74_100_28(c); }

/* (fighter): 1 when its +366 is at least 48 and its +536 is clear, else 0. */
SFA_FUNC(088EF434, fighter_ready_536) {
    gaddr f = ARG(0);
    ARG(1) = (int32_t)S16(f + 366) < 48;
    c->r[2] = 0;
    if (ARG(1) != 0) return;
    ARG(0) = *B(f + 536);
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

SFA_FUNC(088F7F04, fighter_ready_48_c) { fighter_ready(c, 1, 48); }

SFA_FUNC(08909FF0, fighter_ready_48_f) { fighter_ready(c, 1, 48); }

SFA_FUNC(088F7F74, fighter_ready_144_up) { fighter_ready(c, 0, 144); }

/* (fighter): when its +366 is at least 48, its +193 takes the low byte of +290 and 1 is returned;
   else 0. */
SFA_FUNC(08906898, fighter_take_290_at_48) {
    ARG(1) = (int32_t)S16(ARG(0) + 366) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = *H(ARG(0) + 290);
    c->r[2] = 1;
    *B(ARG(0) + 193) = (uint8_t)ARG(1);
}

/* (fighter): 1 when its +251 is set or its +254 is; else 0. */
SFA_FUNC(0895CD58, fighter_251_or_254) {
    ARG(1) = (uint32_t)S8(ARG(0) + 251);
    c->r[2] = 0;
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 254);
        if (ARG(0) == 0) return;
    }
    c->r[2] = 1;
}

/* (obj): 1 unless its +73 is set and its +100 is below zero. */
SFA_FUNC(0895CDBC, obj_not_rising_73) {
    ARG(1) = (uint32_t)S8(ARG(0) + 73);
    c->r[2] = 0;
    if (ARG(1) != 0) {
        ARG(0) = *W(ARG(0) + 100);
        if ((int32_t)ARG(0) < 0) return;
    }
    c->r[2] = 1;
}

/* (fighter): 1 when its +386 is not 1 and its +366 is at least 48 (72 below), else 0; and 0x0890A094:
   1 when +386 is 1 and +366 is at least 72. */
SFA_FUNC(08909FA8, fighter_not_1_at_48) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (ARG(1) != 1) {
        ARG(0) = (int32_t)S16(f + 366) < 48;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}

SFA_FUNC(0890A094, fighter_is_1_at_72) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 1;
    if (ARG(1) == 1) {
        ARG(0) = (int32_t)S16(f + 366) < 72;
        if (ARG(0) == 0) return;
    }
    c->r[2] = 0;
}

/* (fighter): 1 when its +386 is not 1 and its +366 is at least 144, else 0. */
SFA_FUNC(08910550, fighter_not_1_at_144) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (ARG(1) == 1) return;
    ARG(0) = (int32_t)S16(f + 366) < 144;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): 1 when its +386 and +536 are clear and its +366 is at least 48, else 0. */
SFA_FUNC(0892AE80, fighter_ready_536_48) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = *B(f + 536);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S16(f + 366);
    c->r[2] = (int32_t)ARG(0) >= 48;
}

SFA_FUNC(08994BFC, fighter_not_1_at_48_e) { fighter_not_1_at(c, 48); }

SFA_FUNC(089A37BC, fighter_not_1_at_48_f) { fighter_not_1_at(c, 48); }

/* (fighter): 1 when its +386 is clear, its +366 is at least 48 and its +536 is clear, else 0. */
SFA_FUNC(088F7ECC, fighter_ready_48_536) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (int32_t)S16(f + 366) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}

/* (fighter): 0 when its +386 is below zero; else 1 when its +251 is set or its +542 is clear. */
SFA_FUNC(088F7FD8, fighter_free_251_or_not_542_b) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if ((int32_t)ARG(1) < 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(f + 251);
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S8(f + 542);
        if (ARG(0) != 0) { c->r[2] = 0; return; }
    }
    c->r[2] = 1;
}

SFA_FUNC(08994B54, fighter_600_ready_144_b) { fighter_600_ready_144(c); }

SFA_FUNC(08874434, step_by_255_2028) { step_by_255(c, 0x08A22028u, 0x0887445Cu); }

SFA_FUNC(08874468, step_by_255_2044) { step_by_255(c, 0x08A22044u, 0x08874490u); }

SFA_FUNC(0887449C, step_by_255_2060) { step_by_255(c, 0x08A22060u, 0x088744C4u); }

SFA_FUNC(088744D0, step_by_255_207c) { step_by_255(c, 0x08A2207Cu, 0x088744F8u); }

SFA_FUNC(08874504, step_by_255_2098) { step_by_255(c, 0x08A22098u, 0x0887452Cu); }

SFA_FUNC(08874538, step_by_255_20b4) { step_by_255(c, 0x08A220B4u, 0x08874560u); }

/* (fighter): 1 when its +536 is clear, its +73 set and its +22 above its +132 + 48, else 0. */
SFA_FUNC(088F7E8C, fighter_high_above_132) {
    gaddr f = ARG(0);
    ARG(1) = *B(f + 536);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(f + 73);
    if (ARG(1) == 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S16(f + 132) + 0x30;
    ARG(0) = (int32_t)ARG(1) < (int32_t)S16(f + 22);
    c->r[2] = ARG(0) != 0;
}

/* (fighter): 1 when its +386 is clear, its +366 at least 48, its +73 set and its +536 clear. */
SFA_FUNC(088F7F30, fighter_ready_73_536) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (int32_t)S16(f + 366) < 48;
    if (ARG(1) != 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(f + 73);
    if (ARG(1) == 0) { c->r[2] = 0; return; }
    ARG(0) = *B(f + 536);
    c->r[2] = ARG(0) == 0;
}



void f_0882324C(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj): its record's (+88) first of four slots (0xC0 apart, the owner at +40) that holds it let go. As
 * the PSP code has it, only the first slot is looked at. Then 0x0882324C (0x20 frame). */
SFA_FUNC(088B1E8C, let_go_of_slot) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = 3;
    *W(c->r[29] + 16) = c->r[31];
    for (;;) {
        ARG(3) = *W(ARG(1) + 40);
        int found = ARG(3) == ARG(0);
        ARG(2) -= 1;
        if (found) { *W(ARG(1) + 40) = 0; break; }
        int again = (int32_t)ARG(2) < 0;
        ARG(1) += 0xC0;
        if (!again) break;
    }
    f_0882324C(c);
    frame_out(c);
}

/* (obj, src): +12 and +24 cleared; +14, +26, +60, +64, +76, +66, +78 from the src's eight fields. */
SFA_FUNC(0888A8DC, obj_from_src) {
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    ARG(2) = *H(ARG(1));      *H(ARG(0) + 14) = (uint16_t)ARG(2);
    ARG(2) = *H(ARG(1) + 2);  *H(ARG(0) + 26) = (uint16_t)ARG(2);
    ARG(2) = *W(ARG(1) + 4);  *W(ARG(0) + 60) = ARG(2);
    ARG(2) = *H(ARG(1) + 8);  *H(ARG(0) + 64) = (uint16_t)ARG(2);
    ARG(2) = *H(ARG(1) + 10); *H(ARG(0) + 76) = (uint16_t)ARG(2);
    ARG(2) = *H(ARG(1) + 12); *H(ARG(0) + 66) = (uint16_t)ARG(2);
    ARG(1) = *H(ARG(1) + 14); *H(ARG(0) + 78) = (uint16_t)ARG(1);
}

/* (fighter): 0 unless +73 is set and +78 above zero; then whether its floor (+132) plus 0x40 (0x58
 * while rising, +100 below zero) is below its y (+22). */
SFA_FUNC(08994B08, above_floor_by) {
    ARG(1) = (uint32_t)S8(ARG(0) + 73);
    if (ARG(1) == 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    if ((int32_t)ARG(1) <= 0) { c->r[2] = 0; return; }
    ARG(2) = *W(ARG(0) + 100);
    ARG(1) = (int32_t)ARG(2) >= 0 ? 0x40 : 0x58;
    ARG(2) = (uint32_t)S16(ARG(0) + 132);
    c->r[2] = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = ARG(2) + ARG(1);
    c->r[2] = (int32_t)ARG(0) < (int32_t)c->r[2];
}



void f_088A0594(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (obj, src): the next step, +148 cleared, +86 = 8, +14, +15, +38 from the src, +36 cleared, then
 * 0x088A0594 (0x20 frame). */
SFA_FUNC(0889FDC4, next_from_src_then_0594) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    ARG(3) = 8;
    *W(ARG(0) + 148) = 0;
    *H(ARG(0) + 86) = 8;
    ARG(2) = *B(ARG(1) + 14); *B(ARG(0) + 14) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 15); *B(ARG(0) + 15) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 38);
    *H(ARG(0) + 36) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 38) = (uint16_t)ARG(1);
    f_088A0594(c);
    frame_out_tails444(c);
}

/* (fighter): 0 unless +73 is set and +78 above zero; then whether its y (+22) is at least its floor
 * (+132) plus 0x40 (0x58 while +100 is below zero). */
SFA_FUNC(0895CDE0, at_or_above_floor_by) {
    ARG(1) = (uint32_t)S8(ARG(0) + 73);
    if (ARG(1) == 0) { c->r[2] = 0; return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    if ((int32_t)ARG(1) <= 0) { c->r[2] = 0; return; }
    ARG(2) = *W(ARG(0) + 100);
    ARG(1) = (int32_t)ARG(2) < 0 ? 0x58 : 0x40;
    ARG(2) = (uint32_t)S16(ARG(0) + 132);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = ARG(2) + ARG(1);
    c->r[2] = ((int32_t)ARG(0) < (int32_t)ARG(1)) ^ 1;
}



void f_08823338(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (rec): the bytes at 0x0950FF4A and 0x0950FF48 = 1, objects 0x08823338 (0x1B, 5) and (0x1B, 6), then
 * the rec's step 2 (+4; +6 cleared) (0x20 frame). */
SFA_FUNC(088D4AE4, two_1b_then_step_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 0x0950FF40u;
    ARG(0) = 1;
    *B(0x0950FF40u + 10) = 1;
    *B(0x0950FF40u + 8) = 1;
    ARG(0) = 0x1B;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 5;
    f_08823338(c);
    ARG(0) = 0x1B; c->r[5] = 6;
    f_08823338(c);
    ARG(0) = 2;
    *H(c->r[16] + 4) = 2;
    *H(c->r[16] + 6) = 0;
    frame_s0_out(c);
}



void f_08994834(Cpu *c);
void f_08999428(Cpu *c);

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 after act when it has a partner (+600), its +386 is clear, its +366 is 144 or more
 * and chk says so; else v0 = 0 (0x20 frame). Two copies. */
static void act_if_partner_ready_at(Cpu *c, void (*chk)(Cpu *), void (*act)(Cpu *), uint32_t b_chk, uint32_t b_act) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 600);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 366);
            ARG(0) = (int32_t)ARG(0) < 144;
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = b_chk; chk(c);
                if (c->r[2] != 0) {
                    ARG(0) = c->r[16]; c->r[31] = b_act; act(c);
                    c->r[2] = 1;
                    frame_s0_out_tails448(c);
                    return;
                }
            }
        }
    }
    c->r[2] = 0;
    frame_s0_out_tails448(c);
}

/* (fighter): v0 = 1 when it is at steps 1, 1, 1, 1 with +73 and +702 clear and +112 not below zero,
 * else 0. */
SFA_FUNC(0890A01C, at_steps_1111_free) {
    ARG(1) = *B(ARG(0) + 6);
    ARG(2) = *B(ARG(0) + 7);
    ARG(1) <<= 8;
    ARG(3) = *B(ARG(0) + 4);
    c->r[8] = *B(ARG(0) + 5);
    ARG(1) |= ARG(2);
    ARG(2) = ARG(3) << 24;
    ARG(3) = c->r[8] << 16;
    ARG(2) |= ARG(3);
    ARG(1) |= ARG(2);
    c->r[2] = 0;
    if (ARG(1) != 0x01010101u) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 73);
    if (ARG(1) != 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 702);
    if (ARG(1) != 0) return;
    ARG(0) = (uint32_t)S16(ARG(0) + 112);
    if ((int32_t)ARG(0) < 0) return;
    c->r[2] = 1;
}

SFA_FUNC(08994B88, f4834_if_partner_ready) { act_if_partner_ready_at(c, f_08999428, f_08994834, 0x08994BC4u, 0x08994BD4u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out_tails454(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): at step 0, +7 = 1, +262 = 1, +254 one down unless its +80 is set, +696 cleared and
 * 0x088616EC (fighter, k); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). Two copies. */
static void start_262_254_16ec_or_by_75_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = b[1]; f_0886469C(c); }
        else { c->r[31] = b[2]; f_08861848(c); }
        frame_out_tails454(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 696) = 0;
    c->r[5] = k; c->r[31] = b[0]; f_088616EC(c);
    frame_out_tails454(c);
}

SFA_FUNC(0895CE74, start_262_254_16ec_0_or_by_75) {
    static const uint32_t b[3] = { 0x0895CEB4u, 0x0895CED4u, 0x0895CEE8u };
    start_262_254_16ec_or_by_75_at(c, 0, b);
}



void f_088B0A50(Cpu *c);
void f_088B0AA8(Cpu *c);

static void frame_s0_out_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): step (+4) one up and its picture set (+148, +164 cleared, +86 = 12, +9 = 3, +38 and +11..+15
 * cleared, +24 = 5), then 0x088B0A50 and 0x088B0AA8 (0x20 frame). */
SFA_FUNC(088B04DC, set_picture_c_0a50_0aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 0xC;
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = 0xC;
    ARG(0) = 3;
    *W(c->r[16] + 164) = 0;
    c->r[5] = 0;
    *B(c->r[16] + 9) = 3;
    *H(c->r[16] + 38) = 0;
    for (int k = 15; k >= 12; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 5;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 5;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088B0A50(c);
    ARG(0) = c->r[16]; f_088B0AA8(c);
    frame_s0_out_tails455(c);
}



/* (): the player record's (0x09525DA0) +4 by the half-words at 0x08A3E8B8 for each of the 16 bits set
 * in the half-word at 0x08A058F2; it becomes 9999 when the low three bits of the byte at 0x08A058F0
 * are all set. */
SFA_FUNC(088D43BC, add_bonus_by_bits) {
    c->r[9] = 0x08A058A0u;
    ARG(2) = 0x09525DA0u;
    c->r[8] = (uint32_t)S16(c->r[9] + 82);
    ARG(0) = 0x08A3E8B8u;
    c->r[10] = 0;
    ARG(3) = 1;
    ARG(1) = *W(ARG(2) + 4);
    do {
        c->r[11] = ARG(3) << (c->r[10] & 31);
        c->r[11] = c->r[8] & c->r[11];
        if (c->r[11] != 0) {
            c->r[11] = *H(ARG(0));
            ARG(1) += c->r[11];
        }
        c->r[10] += 1;
        c->r[11] = c->r[10] < 0x10u;
        ARG(0) += 2;
    } while (c->r[11] != 0);
    ARG(0) = (uint32_t)S8(c->r[9] + 80);
    *W(ARG(2) + 4) = ARG(1);
    ARG(0) &= 7;
    ARG(1) = 7;
    int other = ARG(0) != 7;
    ARG(0) = 0x270F;
    if (!other) *W(ARG(2) + 4) = 0x270F;
}

/* (rec): +12 with bits 0x2000, 0x4000, 0x20000000 and 0x80000000 cleared, +44 the count of bits still
 * set; when its +47 is set, it is cleared once (+44 + 5) / 6 is 1. */
SFA_FUNC(088D4870, count_bits_12_into_44) {
    c->r[8] = *W(ARG(0) + 12);
    ARG(1) = 0x5FFF9FFFu;
    c->r[8] &= ARG(1);
    *W(ARG(0) + 12) = c->r[8];
    ARG(3) = 0;
    ARG(2) = 0;
    ARG(1) = 1;
    c->r[9] = 1;
    int more;
    do {
        c->r[9] = c->r[8] & c->r[9];
        if (c->r[9] != 0) ARG(3) += 1;
        ARG(2) += 1;
        more = (int32_t)ARG(2) < 32;
        c->r[9] = ARG(1) << (ARG(2) & 31);
    } while (more);
    ARG(1) = (uint32_t)S8(ARG(0) + 47);
    *B(ARG(0) + 44) = (uint8_t)ARG(3);
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 44) + 5;
    ARG(2) = 6;
    DIV(c, ARG(1), ARG(2));
    ARG(1) = c->lo - 1;
    if (ARG(1) != 0) return;
    *B(ARG(0) + 47) = 0;
}

/* (obj, size): from the 16-byte size record, +12 and +24 the negated halves of its +0 and +2, +14 and
 * +26 those as they are, +60 its +4, +64, +76, +66, +78 its +8, +10, +12, +14. */
SFA_FUNC(088EB338, set_box_from_size) {
    ARG(2) = 0 - (uint32_t)*H(ARG(1));
    ARG(3) = (uint32_t)((int32_t)ARG(2) >> 1) >> 31;
    ARG(2) = (uint32_t)((int32_t)(ARG(2) + ARG(3)) >> 1);
    *H(ARG(0) + 12) = (uint16_t)ARG(2);
    ARG(2) = 0 - (uint32_t)*H(ARG(1) + 2);
    ARG(3) = (uint32_t)((int32_t)ARG(2) >> 1) >> 31;
    ARG(2) = (uint32_t)((int32_t)(ARG(2) + ARG(3)) >> 1);
    *H(ARG(0) + 24) = (uint16_t)ARG(2);
    ARG(2) = *H(ARG(1));
    *H(ARG(0) + 14) = (uint16_t)ARG(2);
    ARG(2) = *H(ARG(1) + 2);
    *H(ARG(0) + 26) = (uint16_t)ARG(2);
    ARG(2) = *W(ARG(1) + 4);
    *W(ARG(0) + 60) = ARG(2);
    ARG(2) = *H(ARG(1) + 8);
    *H(ARG(0) + 64) = (uint16_t)ARG(2);
    ARG(2) = *H(ARG(1) + 10);
    *H(ARG(0) + 76) = (uint16_t)ARG(2);
    ARG(2) = *H(ARG(1) + 12);
    *H(ARG(0) + 66) = (uint16_t)ARG(2);
    ARG(1) = *H(ARG(1) + 14);
    *H(ARG(0) + 78) = (uint16_t)ARG(1);
}



void f_088B0A50(Cpu *c);
void f_088B0AA8(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +4 one up, +148 and +164 cleared, +86 = 12, +9 = 3, +38, +15..+11 cleared, +24 = 5, then
 * 0x088B0A50 and 0x088B0AA8, and +82, +34, +32 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(088B06B8, reset_obj_a50_aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[16] + 148) = 0;
    *H(c->r[16] + 86) = 0xC;
    *W(c->r[16] + 164) = 0;
    c->r[5] = 0;
    *B(c->r[16] + 9) = 3;
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 24) = 5;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088B0A50(c);
    ARG(0) = c->r[16]; f_088B0AA8(c);
    *H(c->r[16] + 82) = 0;
    *H(c->r[16] + 34) = 0;
    *H(c->r[16] + 32) = 0;
    frame_s0_out_tails458(c);
}


void f_0880A6CC(Cpu *c);
void f_08823338(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D5E7C(Cpu *c);

/* The end of a routine with s0..s2 kept in a 0x30 frame (s2 a rec): its +4 one up and +6 cleared; then
 * +4 one up more when s0's +472 is set, else unless 0x088D5E7C says so 0x08823338 (0x10, 0) and (0x10,
 * 1); then 0x0880A6CC (0x089FE0D0, 2, 0x58, 5, 0xB), 0x08837690 and 0x08887AFC. */
SFA_FUNC(08830BE0, tail_rec_4_5e7c_a6cc_7690_7afc) {
    ARG(0) = *H(c->r[18] + 4);
    *H(c->r[18] + 6) = 0;
    ARG(0) += 1;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 472);
    if (ARG(0) != 0) {
        ARG(0) = *H(c->r[18] + 4) + 1u;
        *H(c->r[18] + 4) = (uint16_t)ARG(0);
    } else {
        f_088D5E7C(c);
        if (c->r[2] == 0) {
            ARG(0) = 0x10; ARG(1) = 0; f_08823338(c);
            ARG(0) = 0x10; ARG(1) = 1; f_08823338(c);
        }
    }
    ARG(1) = 2;
    ARG(2) = 0x58;
    ARG(3) = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE0D0u; f_0880A6CC(c);
    f_08837690(c);
    f_08887AFC(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}



void f_0880A6CC(Cpu *c);
void f_08823338(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D5E7C(Cpu *c);

/* The end of a routine with s0..s2 kept in a 0x30 frame (s2 a rec): its +4 one up and +6 cleared; then
 * +4 one up more when s0's +472 is set, else unless 0x088D5E7C says so 0x08823338 (0x10, 0) and (0x10,
 * 1); then 0x0880A6CC (0x089FE0D0, 2, 0x58, 5, 0xB), 0x08837690 and 0x08887AFC (the same end as
 * 0x08830BE0). */
SFA_FUNC(08830B48, tail_rec_4_5e7c_a6cc_7690_7afc_b) {
    ARG(0) = *H(c->r[18] + 4);
    *H(c->r[18] + 6) = 0;
    ARG(0) += 1;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 472);
    if (ARG(0) != 0) {
        ARG(0) = *H(c->r[18] + 4) + 1u;
        *H(c->r[18] + 4) = (uint16_t)ARG(0);
    } else {
        f_088D5E7C(c);
        if (c->r[2] == 0) {
            ARG(0) = 0x10; ARG(1) = 0; f_08823338(c);
            ARG(0) = 0x10; ARG(1) = 1; f_08823338(c);
        }
    }
    ARG(1) = 2;
    ARG(2) = 0x58;
    ARG(3) = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE0D0u; f_0880A6CC(c);
    f_08837690(c);
    f_08887AFC(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_088B0A50(Cpu *c);
void f_088B0AA8(Cpu *c);

static void frame_out_tails462(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails462(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): at step 0, step 1, +262 = 1, +254 one down unless its +80 is set, +235 and +696 cleared,
 * +82 = 0x4F and 0x088616EC (fighter, 0x20); later its count at +82 one down and 0x0886469C once it runs
 * below zero, else 0x08861848 (0x20 frame). */
SFA_FUNC(089A39C4, start_16ec_20_count_82_469c) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if ((int32_t)c->r[5] < 0) { f_0886469C(c); }
        else { f_08861848(c); }
        frame_out_tails462(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)c->r[5];
    }
    *B(ARG(0) + 235) = 0;
    c->r[5] = 0x4F;
    *B(ARG(0) + 696) = 0;
    *H(ARG(0) + 82) = 0x4F;
    c->r[5] = 0x20; f_088616EC(c);
    frame_out_tails462(c);
}

/* (obj): +4 one up, +148, +164 cleared, +86 = 12, +9 its +78, +38 and +14..+11 cleared, +24 = 5, bit 0
 * set in the half at 0x08E75926, then 0x088B0A50 and 0x088B0AA8 (s0 kept, 0x20 frame). */
SFA_FUNC(088B02F0, reset_obj_mark_5926_a50_aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[16] + 148) = 0;
    ARG(0) = 0xC;
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    *H(c->r[16] + 86) = 0xC;
    *W(c->r[16] + 164) = 0;
    c->r[5] = 0;
    *B(c->r[16] + 9) = (uint8_t)c->r[6];
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 14) = 0;
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 11) = 0;
    ARG(0) = 5;
    c->r[5] = 0x08E75910u;
    *H(c->r[16] + 24) = 5;
    ARG(0) = (uint32_t)S16(c->r[5] + 22);
    c->r[6] = ARG(0) & 0xFF & 1;
    *W(c->r[29] + 20) = c->r[31];
    int set = c->r[6] != 0;
    ARG(0) |= 1;
    if (!set) *H(c->r[5] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_088B0A50(c);
    ARG(0) = c->r[16]; f_088B0AA8(c);
    frame_s0_out_tails462(c);
}



void f_0882196C(Cpu *c);
void f_088A0588(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, source): 0x088A0588 when the source's +1 is clear; with the source's opponent's (+92) +338 at
 * 0x1C it takes the source's +11, +12, +13 + 0xC, spot (+18, +22) and +24, +1 = 1, and on a new +36 runs
 * 0x0882196C (obj, the word at 0x08A289A0 + 0x130); else 0x088A0588 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0889FE10, follow_source_by_338_1c) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) { ARG(0) = c->r[17]; f_088A0588(c); }
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 0x1C;
    ARG(0) = (uint32_t)S8(ARG(0) + 338);
    if (ARG(0) != c->r[5]) { ARG(0) = c->r[17]; f_088A0588(c); tail_s0_s1(c); return; }
    *B(c->r[17] + 11) = *B(c->r[16] + 11);
    *B(c->r[17] + 12) = *B(c->r[16] + 12);
    c->r[5] = *B(c->r[16] + 13) + 0xCu;
    *B(c->r[17] + 13) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = 1;
    *H(c->r[17] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[17] + 22) = (uint16_t)c->r[5];
    c->r[5] = *H(c->r[16] + 24);
    c->r[7] = *H(c->r[17] + 36);
    *H(c->r[17] + 24) = (uint16_t)c->r[5];
    *B(c->r[17] + 1) = 1;
    if (ARG(0) != c->r[7]) {
        ARG(0) = (uint32_t)((int32_t)(ARG(0) << 24) >> 24);
        *H(c->r[17] + 36) = (uint16_t)ARG(0);
        ARG(0) = 0x08A28950u;
        c->r[5] = *W(ARG(0) + 80);
        ARG(0) = c->r[17];
        c->r[5] += 0x130; f_0882196C(c);
    }
    tail_s0_s1(c);
}



void f_0880A6CC(Cpu *c);

static void text_a6cc_layer_at(Cpu *c, uint32_t s, uint32_t x, uint32_t y, uint32_t layer, uint32_t ra) {
    ARG(0) = s;
    c->r[5] = 3;
    c->r[6] = x;
    c->r[7] = y;
    c->r[8] = layer;
    c->r[31] = ra; f_0880A6CC(c);
}

/* (_, _, menu): the text 0x08A3E8E7 with its tenth byte 0x9C at (0x84, 0x68), then 0x08A01028 at (0xAE,
 * 0x78) and 0x08A0102C at (0xB4, 0x88), the first lit (layer 3) when +8 of the menu is 0 and the second
 * when it is not (else layer 9), all by 0x0880A6CC (s0, s1 kept, 0x30 frame). */
SFA_FUNC(088D4CC8, draw_two_choices_by_8) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = c->r[6];
    *B(0x08A3E8E7u + 9) = 0x9C;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    text_a6cc_layer_at(c, 0x08A3E8E7u, 0x84, 0x68, 9, 0x088D4D00u);
    c->r[5] = *B(c->r[16] + 8);
    c->r[17] = 0x08A0102Cu;
    if (c->r[5] != 0) text_a6cc_layer_at(c, 0x08A01028u, 0xAE, 0x78, 9, 0x088D4D48u);
    else text_a6cc_layer_at(c, 0x08A01028u, 0xAE, 0x78, 3, 0x088D4D2Cu);
    c->r[16] = *B(c->r[16] + 8);
    if (c->r[16] == 0) text_a6cc_layer_at(c, c->r[17], 0xB4, 0x88, 9, 0x088D4D88u);
    else text_a6cc_layer_at(c, c->r[17], 0xB4, 0x88, 3, 0x088D4D6Cu);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);

static void frame_s0_out_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (): the 0x9B title pieces (kinds 0..7, 9, 0xA, 0xD, 0xE, and two 0xC with +82 3 and 4), six 0x9B kind
 * 8 and six kind 0xB pieces (+82 the index) each with a 0x1B 0x08823338 part (kinds 2 and 3, +98 the
 * index), then 0x1B parts of kind 0, five of kind 1 (+98 the index) and kind 4. */
SFA_FUNC(088D4DE8, title_pieces_spawn) {
    static const uint8_t kinds[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 0xA, 0xD, 0xE, 0xC, 0xC };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    for (int k = 0; k < 14; k++) {
        ARG(0) = 0x9B; c->r[5] = kinds[k];
        c->r[31] = k < 13 ? 0x088D4E00u + 12 * (uint32_t)k : 0x088D4EA4u; f_08822EAC(c);
        if (k == 12) { ARG(0) = 3; *H(c->r[2] + 82) = 3; }
        if (k == 13) { ARG(0) = 4; *H(c->r[2] + 82) = 4; }
    }
    for (int pass = 0; pass < 2; pass++) {
        for (c->r[16] = 0; (int32_t)c->r[16] < 6; ) {
            ARG(0) = 0x9B; c->r[5] = pass == 0 ? 8 : 0xB;
            c->r[31] = pass == 0 ? 0x088D4EBCu : 0x088D4EF0u; f_08822EAC(c);
            *H(c->r[2] + 82) = (uint16_t)c->r[16];
            ARG(0) = 0x1B; c->r[5] = pass == 0 ? 2 : 3;
            c->r[31] = pass == 0 ? 0x088D4ECCu : 0x088D4F00u; f_08823338(c);
            *H(c->r[2] + 98) = (uint16_t)c->r[16];
            c->r[16] += 1;
            ARG(0) = 0x9B;
        }
    }
    ARG(0) = 0x1B; c->r[5] = 0;
    f_08823338(c);
    for (c->r[16] = 0; (int32_t)c->r[16] < 5; ) {
        ARG(0) = 0x1B; c->r[5] = 1;
        f_08823338(c);
        *H(c->r[2] + 98) = (uint16_t)c->r[16];
        c->r[16] += 1;
    }
    ARG(0) = 0x1B; c->r[5] = 4;
    f_08823338(c);
    frame_s0_out_tails475(c);
}



void f_0880A6CC(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D5E44(Cpu *c);
void f_088D5E7C(Cpu *c);
void f_088E348C(Cpu *c);
void f_08830D9C(Cpu *c);

/* The end of the versus-setup menu (a0 the mode's +114, s0 the mode, s2 7): its title (0x089FE0D0 for
 * mode 7, else 0x089FE174) and, unless 0x088D5E7C, the two choices 0x089FE0E0 / 0x089FE0F8 lit by +22;
 * then 0x08837690 and 0x08887AFC, s0..s4 and ra back from +32 and the 0x40 frame gone. */
static void versus_menu_end(Cpu *c) {
    int seven = ARG(0) == c->r[18];
    ARG(0) = seven ? 0x089FE0D0u : 0x089FE174u;
    c->r[5] = 2; c->r[6] = 0x58; c->r[7] = 5; c->r[8] = 0xB;
    c->r[31] = seven ? 0x08830F30u : 0x08830F50u; f_0880A6CC(c);
    f_088D5E7C(c);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        if (ARG(0) != 0) { c->r[16] = 3; ARG(0) = 9; }
        else { ARG(0) = 3; c->r[16] = 9; }
        c->r[8] = ARG(0);
        ARG(0) = 0x089FE0E0u; c->r[5] = 3; c->r[6] = 0x90; c->r[7] = 0xAD;
        f_0880A6CC(c);
        ARG(0) = 0x089FE0F8u; c->r[5] = 3; c->r[6] = 0x90; c->r[7] = 0xBD; c->r[8] = c->r[16];
        f_0880A6CC(c);
    }
    f_08837690(c);
    f_08887AFC(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (window): for rows 1..3 (+92) its place from the 0x08A269D8 pair for the cursor (+22 of 0x08E75910
 * plus 1, or 5 in mode 6 with 0x088D5E44) and its red-ish colour (+48..+51) pulsing between 0x40 and
 * 0xF0 by 4 (+131 the direction) (s0..s2 and ra kept at +0, 0x10 frame). */
SFA_FUNC(0888A590, row_window_pulse) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 92);
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 12) = c->r[31];
    if ((int32_t)ARG(0) > 0 && (int32_t)ARG(0) < 4) {
        c->r[5] = 0x08E75910u;
        c->r[18] = (uint32_t)S16(c->r[5] + 22);
        c->r[5] = (uint32_t)S8(c->r[5] + 114);
        ARG(0) = 6;
        c->r[17] = 1;
        if (c->r[5] == ARG(0)) {
            f_088D5E44(c);
            if (c->r[2] != 0) c->r[17] = 5;
        }
        ARG(0) = c->r[18] + c->r[17];
        ARG(0) = (ARG(0) * 6) & 0xFF;
        ARG(0) = ARG(0) + ARG(0) + 0x08A269D8u;
        c->r[5] = (uint32_t)S16(ARG(0));
        ARG(0) += 2;
        *H(c->r[16] + 6) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(ARG(0));
        ARG(0) = *B(c->r[16] + 131);
        *H(c->r[16] + 10) = (uint16_t)c->r[5];
        c->r[18] = *B(c->r[16] + 48);
        if (ARG(0) == 0) {
            c->r[18] -= 4;
            c->r[5] = (int32_t)c->r[18] < 64;
            ARG(0) ^= 1;
            if (c->r[5] != 0) {
                c->r[5] = 0x40;
                *B(c->r[16] + 131) = (uint8_t)ARG(0);
                for (int k = 3; k >= 0; k--) *B(c->r[16] + 48 + k) = 0x40;
            } else {
                *B(c->r[16] + 48) = (uint8_t)c->r[18];
                for (int k = 1; k < 4; k++) *B(c->r[16] + 48 + k) = (uint8_t)(*B(c->r[16] + 48 + k) - 4);
            }
        } else {
            c->r[18] += 4;
            c->r[5] = (int32_t)c->r[18] < 241;
            ARG(0) ^= 1;
            if (c->r[5] == 0) {
                c->r[5] = 0xF0;
                *B(c->r[16] + 131) = (uint8_t)ARG(0);
                for (int k = 3; k >= 0; k--) *B(c->r[16] + 48 + k) = 0xF0;
            } else {
                *B(c->r[16] + 48) = (uint8_t)c->r[18];
                for (int k = 1; k < 4; k++) *B(c->r[16] + 48 + k) = (uint8_t)(*B(c->r[16] + 48 + k) + 4);
            }
        }
    } else if ((int32_t)ARG(0) > 0) {
        c->r[5] = 0x08E70000u;
    }
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}

/* (window): the option texts (0x089FEF98, 0x089FEFA4 unless the side's block (0x09358528 / 0x0935887C
 * by bit 1 of +53 of 0x08E75910) has +58, 0x089FEFB0, 0x089FEFB8), +10 the cursor row from 0x08A26B64,
 * and its green (+42) pulsing between 8 and 0x80 by 4 into +43..+45 (s0..s2 and ra kept at +32, 0x30
 * frame). */
SFA_FUNC(0888ACAC, options_texts_pulse_b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 53);
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[18] = (ARG(0) & 1) ? 0x09358528u : 0x0935887Cu;
    ARG(0) = 0x089FEF98u; c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 0x14; c->r[8] = 3;
    f_0880A6CC(c);
    if (S8(c->r[18] + 58) == 0) {
        ARG(0) = 0x089FEFA4u; c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 0x44; c->r[8] = 9;
        f_0880A6CC(c);
    }
    ARG(0) = 0x089FEFB0u; c->r[5] = 2; c->r[6] = 0xA0; c->r[7] = 0x74; c->r[8] = 9;
    f_0880A6CC(c);
    ARG(0) = 0x089FEFB8u; c->r[5] = 2; c->r[6] = 0xA0; c->r[7] = 0xA4; c->r[8] = 9;
    f_0880A6CC(c);
    c->r[5] = (uint32_t)S16(*H(c->r[17] + 8) * 2 + 0x08A26B64u);
    ARG(0) = *B(c->r[16] + 131);
    *H(c->r[16] + 10) = (uint16_t)c->r[5];
    c->r[17] = *B(c->r[16] + 42);
    if (ARG(0) != 0) {
        c->r[17] -= 4;
        c->r[5] = (int32_t)c->r[17] < 8;
        ARG(0) ^= 1;
        if (c->r[5] != 0) { c->r[5] = 8; *B(c->r[16] + 131) = (uint8_t)ARG(0); *B(c->r[16] + 42) = 8; }
        else *B(c->r[16] + 42) = (uint8_t)c->r[17];
    } else {
        c->r[17] += 4;
        c->r[5] = (int32_t)c->r[17] < 129;
        ARG(0) ^= 1;
        if (c->r[5] == 0) { c->r[5] = 0x80; *B(c->r[16] + 131) = (uint8_t)ARG(0); *B(c->r[16] + 42) = 0x80; }
        else *B(c->r[16] + 42) = (uint8_t)c->r[17];
    }
    c->r[17] = *B(c->r[16] + 42);
    *B(c->r[16] + 45) = (uint8_t)c->r[17];
    *B(c->r[16] + 44) = (uint8_t)c->r[17];
    *B(c->r[16] + 43) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (tail, s4 the pad keys, s3 the side): a confirm (0x80) starts the match (+20 0, +4 3, sound 0x39):
 * the side's (0x092E3EA0 / 0x092E4338 by s3 bit 1) record reset (+338 / +386 from +448 / +450, +420
 * 0x90, +340 2), for +79 4 the other side's +400 / +404 clear and +340 1, then +53 / +41 / +57 from
 * 0x08B01F36 in mode 7 (else 3, with both sides' +424 / +412 / +336 clear) and 0x088E348C (1); then
 * the menu's end. */
SFA_FUNC(08830D9C, versus_menu_confirm) {
    ARG(0) = c->r[20] & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = 3;
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 4) = 3;
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        f_0887C4CC(c);
        ARG(0) = (c->r[19] & 1) != 0 ? 0x092E3EA0u : 0x092E4338u;
        *B(ARG(0) + 432) = 0;
        *B(ARG(0) + 431) = 0;
        *B(ARG(0) + 428) = 0;
        *B(ARG(0) + 385) = 0;
        *B(ARG(0) + 430) = 0;
        *B(ARG(0) + 356) = 0;
        *B(ARG(0) + 451) = 0;
        *H(ARG(0) + 426) = 0;
        *B(ARG(0) + 376) = 0;
        *B(ARG(0) + 374) = 0;
        *B(ARG(0) + 373) = 0;
        *H(ARG(0) + 404) = 0;
        c->r[6] = (uint32_t)S8(ARG(0) + 448);
        *W(ARG(0) + 400) = 0;
        *W(ARG(0) + 352) = 0;
        c->r[5] = (uint32_t)S8(ARG(0) + 450);
        *B(ARG(0) + 338) = (uint8_t)c->r[6];
        c->r[6] = 0x90;
        *B(ARG(0) + 386) = (uint8_t)c->r[5];
        *H(ARG(0) + 420) = 0x90;
        *H(ARG(0) + 424) = 0;
        *B(ARG(0) + 412) = 0;
        c->r[5] = 2;
        *B(ARG(0) + 336) = 0;
        *B(ARG(0) + 340) = 2;
        *B(ARG(0) + 341) = 0;
        ARG(0) = (uint32_t)S8(c->r[17] + 79);
        c->r[5] = 4;
        if (ARG(0) == c->r[5]) {
            ARG(0) = (S8(c->r[16] + 53) & 1) != 0 ? 0x092E4338u : 0x092E3EA0u;
            c->r[5] = 0;
            *H(ARG(0) + 404) = 0;
            c->r[6] = 1;
            *W(ARG(0) + 400) = 0;
            *B(ARG(0) + 340) = 1;
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 114);
        if (ARG(0) == c->r[18]) {
            ARG(0) = (uint32_t)S8(0x08B01F36u);
            *B(c->r[16] + 53) = (uint8_t)ARG(0);
            *B(c->r[16] + 41) = (uint8_t)ARG(0);
            *B(c->r[16] + 57) = (uint8_t)ARG(0);
        } else {
            ARG(0) = 3;
            *B(c->r[16] + 53) = 3;
            *B(c->r[16] + 41) = 3;
            *B(c->r[16] + 57) = 3;
            for (int k = 0; k < 2; k++) {
                ARG(0) = k == 0 ? 0x092E3EA0u : 0x092E4338u;
                *H(ARG(0) + 424) = 0;
                *B(ARG(0) + 412) = 0;
                *B(ARG(0) + 336) = 0;
            }
        }
        ARG(0) = c->r[16]; c->r[5] = 1;
        f_088E348C(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 114);
    versus_menu_end(c);
}

/* (mode, round): the versus-setup menu: the keys (s4) from the pad words of 0x08E75BA0 (+12 / +56 by
 * 0x08B01F36 bit 1 in mode 7, else both unless 0x088D5E44, with s3 the side +53); with no +23 and
 * 0x088D5E44 the +20 wait runs down to the start (+22 1, +4 3, 0x088E348C (1)); then, unless
 * 0x088D5E7C, up / down (0xC) flips +22 with sound 0x38, or the confirm (0x08830D9C); then the menu's
 * end (s0..s4 and ra kept at +32, 0x40 frame). */
SFA_FUNC(08830C78, versus_menu_step) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 48) = c->r[20];
    c->r[6] = (uint32_t)S8(ARG(0) + 114);
    c->r[20] = 0x08E75BA0u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = 7;
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 52) = c->r[31];
    c->r[17] = c->r[5];
    if (c->r[6] == c->r[18]) {
        ARG(0) = 0x08B00000u;
        c->r[19] = (uint32_t)S8(0x08B01F36u);
        ARG(0) = c->r[19] & 1;
        c->r[5] = (uint32_t)S8(c->r[17] + 23);
        c->r[20] = *W(c->r[20] + (ARG(0) != 0 ? 12 : 56)) & 0xFFFF;
    } else {
        f_088D5E44(c);
        ARG(0) = *W(c->r[20] + 12);
        c->r[5] = (uint32_t)S8(c->r[17] + 23);
        if (c->r[2] != 0) {
            c->r[19] = 0;
            c->r[20] = ARG(0) & 0xFFFF;
        } else {
            c->r[19] = (uint32_t)S8(c->r[16] + 53);
            c->r[6] = *W(c->r[20] + 56);
            c->r[20] = (ARG(0) | c->r[6]) & 0xFFFF;
        }
    }
    if (c->r[5] == 0) {
        f_088D5E44(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 20) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 20) = (uint16_t)ARG(0);
            int run_out = (int32_t)c->r[5] >> 16 == 0;
            ARG(0) = 1;
            if (run_out) {
                *H(c->r[16] + 20) = 0;
                c->r[5] = 3;
                *H(c->r[16] + 22) = 1;
                *H(c->r[16] + 4) = 3;
                ARG(0) = c->r[16]; c->r[5] = 1;
                f_088E348C(c);
            }
        }
    }
    f_088D5E7C(c);
    ARG(0) = c->r[20] & 0xC;
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 114);
        versus_menu_end(c);
        return;
    }
    if (ARG(0) == 0) {
        f_08830D9C(c);
        return;
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 22) ^ 1;
    ARG(0) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x38; c->r[6] = 0xC0;
    f_0887C4CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 114);
    versus_menu_end(c);
}



void f_088D5E44(Cpu *c);

/* (sprite): its +140 count against the three 6-byte stages of 0x08A3F5CC (the end at +4): past them
 * +128 moves on; within one the colour (+36 + the stage's +2, kept 0..0xFF) into the three colour sets,
 * the place and size moved by the stage's +0 step (+12 back by 384 / 320 of it, +24 by twice it, +14
 * on by 768 / 320 of it, +26 by 4 times it) and the count on (+93 set). */
SFA_FUNC(088EB4B4, sprite_fade_by_stage) {
    c->r[10] = 0x08A3F5CCu;
    ARG(1) = 0;
    c->r[11] = *B(ARG(0) + 140);
    ARG(2) = 0;
    for (;;) {
        ARG(2) = ARG(1) * 6 + c->r[10];
        ARG(2) = (uint32_t)S16(ARG(2) + 4);
        ARG(2) = (int32_t)c->r[11] < (int32_t)ARG(2);
        if (ARG(2) != 0) { ARG(2) = 3; break; }
        ARG(1) = (uint32_t)(int32_t)(int8_t)(ARG(1) + 1);
        ARG(2) = (int32_t)ARG(1) < 3;
        if (ARG(2) == 0) { ARG(2) = 3; break; }
        ARG(2) = ARG(1) + ARG(1);
    }
    if (ARG(1) == ARG(2)) {
        ARG(1) = *B(ARG(0) + 128) + 1;
        *B(ARG(0) + 128) = (uint8_t)ARG(1);
        return;
    }
    ARG(2) = *B(ARG(0) + 36) & 0xFF;
    ARG(3) = ARG(1) + ARG(1);
    ARG(1) += ARG(3);
    c->r[9] = ARG(1) + ARG(1) + c->r[10];
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(2);
    ARG(2) = (uint32_t)S16(c->r[9] + 2);
    c->r[8] = (uint32_t)S16(ARG(0) + 12);
    ARG(1) += ARG(2);
    c->r[10] = (uint32_t)(int32_t)(int16_t)ARG(1);
    ARG(3) = (uint32_t)S16(ARG(0) + 24);
    ARG(2) = (uint32_t)S16(ARG(0) + 14);
    c->r[2] = (int32_t)c->r[10] < 256;
    ARG(1) = (uint32_t)S16(ARG(0) + 26);
    if (c->r[2] == 0) c->r[10] = 0xFF;
    if ((int32_t)c->r[10] < 0) c->r[10] = 0;
    static const uint8_t at[12] = { 51, 50, 49, 48, 45, 44, 43, 42, 39, 38, 37, 36 };
    for (int k = 0; k < 12; k++) *B(ARG(0) + at[k]) = (uint8_t)c->r[10];
    c->r[10] = (uint32_t)S16(c->r[9]) << 7;
    c->r[2] = 0x140;
    c->r[3] = c->r[10] + c->r[10];
    c->r[10] += c->r[3];
    DIV(c, c->r[10], c->r[2]);
    c->r[10] = c->r[11] + 1;
    c->r[11] = 1;
    c->r[3] = c->lo;
    c->r[8] -= c->r[3];
    *H(ARG(0) + 12) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(c->r[9]) * 2;
    ARG(3) -= c->r[8];
    *H(ARG(0) + 24) = (uint16_t)ARG(3);
    ARG(3) = (uint32_t)S16(c->r[9]) << 8;
    c->r[8] = 0 - ARG(3);
    ARG(3) <<= 2;
    ARG(3) = c->r[8] + ARG(3);
    DIV(c, ARG(3), c->r[2]);
    ARG(3) = c->lo;
    ARG(2) += ARG(3);
    *H(ARG(0) + 14) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(c->r[9]) << 2;
    *B(ARG(0) + 140) = (uint8_t)c->r[10];
    ARG(1) += ARG(2);
    *H(ARG(0) + 26) = (uint16_t)ARG(1);
    *B(ARG(0) + 93) = 1;
}

/* (window, +92 its kind): the next step (+128), shown (layer 7, frame 1 - kind, +136 0xA0) with its
 * place and size from the kind's 12-byte row of 0x08A269D8 (kinds 4.. from 0x08A269CC with frame 0;
 * kinds 1..3 the 6th row, or the 30th in mode 6 with 0x088D5E44) and its three colours from the kind's
 * 3 bytes of 0x08A26A38 (s0..s4 and ra kept at the 0x20 frame). */
SFA_FUNC(0888A3CC, menu_window_by_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 128) = (uint8_t)(*B(c->r[16] + 128) + 1);
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = 1;
    ARG(0) = *B(c->r[16] + 92);
    *B(c->r[16] + 93) = 1;
    c->r[6] = 1;
    *B(c->r[16] + 55) = 7;
    c->r[5] = c->r[6] - ARG(0);
    *B(c->r[16] + 56) = (uint8_t)c->r[5];
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    c->r[5] = 0xA0;
    *B(c->r[16] + 3) = 0;
    *W(c->r[29] + 8) = c->r[18];
    *B(c->r[16] + 136) = 0xA0;
    *W(c->r[29] + 12) = c->r[19];
    c->r[5] = (int32_t)ARG(0) < 4;
    c->r[18] = 0x08A269D8u;
    *W(c->r[29] + 16) = c->r[20];
    *W(c->r[29] + 20) = c->r[31];
    c->r[19] = 0x08A26A38u;
    if (c->r[5] == 0) {
        c->r[18] = ARG(0) * 12 + 0x08A269CCu;
        ARG(0) = ARG(0) * 3 + c->r[19] - 3;
        *B(c->r[16] + 56) = 0;
    } else if ((int32_t)ARG(0) > 0) {
        c->r[6] = (uint32_t)S8(0x08E75910u + 114);
        c->r[5] = 6;
        c->r[20] = 6;
        if (c->r[6] == c->r[5]) {
            f_088D5E44(c);
            int alt = c->r[2] != 0;
            ARG(0) = *B(c->r[16] + 92);
            if (alt) c->r[20] = 0x1E;
        }
        c->r[18] = c->r[20] * 2 + c->r[18];
        ARG(0) = ARG(0) * 3 + c->r[19];
    } else {
        c->r[18] = ARG(0) * 12 + c->r[18];
        ARG(0) = ARG(0) * 3 + c->r[19];
    }
    c->r[5] = c->r[18] + 2;
    c->r[6] = ARG(0) + 1;
    c->r[7] = (uint32_t)S16(c->r[18]);
    c->r[8] = c->r[5];
    *H(c->r[16] + 6) = (uint16_t)c->r[7];
    c->r[5] = (uint32_t)S16(c->r[5]);
    c->r[7] = c->r[8] + 2;
    *H(c->r[16] + 10) = (uint16_t)c->r[5];
    static const uint8_t at[4] = { 12, 14, 24, 26 };
    for (int k = 0; k < 4; k++) {
        c->r[5] = (uint32_t)S16(c->r[7]);
        if (k < 3) c->r[7] += 2;
        if (k == 3) *B(c->r[16] + 131) = 0;
        *H(c->r[16] + at[k]) = (uint16_t)c->r[5];
    }
    ARG(0) = *B(ARG(0));
    for (int k = 3; k >= 0; k--) *B(c->r[16] + 36 + (uint32_t)k) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[6]);
    c->r[5] = c->r[6] + 1;
    for (int k = 3; k >= 0; k--) *B(c->r[16] + 42 + (uint32_t)k) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5]);
    *B(c->r[16] + 93) = (uint8_t)c->r[17];
    for (int k = 3; k >= 0; k--) *B(c->r[16] + 48 + (uint32_t)k) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[20] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088765C0(Cpu *c);
void f_088B07E8(Cpu *c);
void f_088B09B8(Cpu *c);

/* A call made inside a frame of its own: the frame (size bytes, ra kept at ra_at) opened, fn called
 * (returning to back) and the frame closed. */
static void framed_call(Cpu *c, uint32_t size, uint32_t ra_at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + ra_at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + ra_at);
    c->r[29] += size;
}

/* Two steps on the same object (s0 kept at +16, ra at +20, 0x20 frame). */
static void two_steps(Cpu *c, void (*f1)(Cpu *), uint32_t b1, void (*f2)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f1(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f2(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, mask): the count by mask (0x088765C0). */
SFA_FUNC(089A54FC, count_by_mask_f) { framed_call(c, 0x20, 16, f_088765C0, 0x089A550Cu); }

/* (obj): swapped, then its +32 / +34 ticked. */
SFA_FUNC(088B07BC, obj_swap_tick_a) { two_steps(c, f_088B07E8, 0x088B07D0u, f_088B09B8, 0x088B07D8u); }



void f_088F7FD8(Cpu *c);

/* By the fighter's +254: 0 when clear, else fn's result. */
static void if_254(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 254);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) c->r[2] = 0;
    else { c->r[31] = back; fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x088F7FD8 when +254 is set, else 0. */
SFA_FUNC(088F7FA0, if_254_f7fd8) { if_254(c, f_088F7FD8, 0x088F7FBCu); }



void f_08814134(Cpu *c);
void f_08814320(Cpu *c);
void f_08814574(Cpu *c);
void f_088325DC(Cpu *c);
void f_088B07E8(Cpu *c);
void f_088B09B0(Cpu *c);

/* (game, state): 0x08814134, slots 29..13 and the select portraits freed, then back to the mode
 * menu. */
SFA_FUNC(088D4D9C, free_all_to_menu) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    f_08814134(c);
    f_08814574(c);
    f_08814320(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    f_088325DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): started (+5 on, +96 from +74, +100 from +28), 0x088B09B0 and 0x088B07E8. */
SFA_FUNC(088B0770, obj_start_09b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = (uint32_t)S8(c->r[16] + 74);
    ARG(0) += 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[16] + 28);
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088B09B0(c);
    ARG(0) = c->r[16]; f_088B07E8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0880B6CC(Cpu *c);
void f_088370D8(Cpu *c);
void f_08837690(Cpu *c);
void f_0886163C(Cpu *c);
void f_0886D440(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D4CC8(Cpu *c);

/* The state (+7) on, 0x0886D440 and 0x088370D8, then move 0x2B, or 0x2F with +73 (each call from
 * its own return address). */
static void step7_2b_2f(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b2b, uint32_t b2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    int alt = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (alt) { c->r[5] = 0x2F; c->r[31] = b2f; f_0886163C(c); }
    else { c->r[5] = 0x2B; c->r[31] = b2b; f_0886163C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0895CF28, step7_2b_2f_g) { step7_2b_2f(c, 0x0895CF48u, 0x0895CF50u, 0x0895CF68u, 0x0895CF78u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089A3878, step7_2b_2f_n) { step7_2b_2f(c, 0x089A3898u, 0x089A38A0u, 0x089A38B8u, 0x089A38C8u); }

/* (tail, a0 the page, s0 / s1 the game): at 0x0950FF40's +10 2 the page (+6, a0 + 1) is set and
 * 0x088D4CC8 (s1, s0, 0x0950FF40); then the shared passes and the end of frame; s0..s3 and ra
 * restored from the 0x30 frame. */
SFA_FUNC(088D4B88, page_set_tail) {
    c->r[18] = 0x0950FF40u;
    c->r[6] = *B(c->r[18] + 10);
    c->r[5] = 2;
    ARG(0) += 1;
    if (c->r[6] == c->r[5]) {
        *H(c->r[17] + 6) = (uint16_t)ARG(0);
        ARG(0) = c->r[17]; c->r[5] = c->r[16]; c->r[6] = c->r[18];
        f_088D4CC8(c);
    }
    f_08837690(c);
    f_08887AFC(c);
    f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_089A5344(Cpu *c);

/* With +76 set: the state (+7) on, out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by
 * +73 (each from its own call) and fn; then 0x08861848. */
static void out76_step(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t b0, uint32_t dx1, uint32_t lk1,
                       uint32_t b1, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = dx1; c->r[6] = lk1; c->r[31] = b1; f_088823E0(c); }
        else { c->r[5] = dx0; c->r[6] = lk0; c->r[31] = b0; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089A38D8, out76_5344) { out76_step(c, 0x13, 0x33, 0x089A3924u, 0xFFFFFFFDu, 0x41, 0x089A393Cu, f_089A5344, 0x089A3944u, 0x089A394Cu); }



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_089613C0(Cpu *c);

/* (fighter): out on +76 (+82 byte 30; 1 / 0x49, or -5 / 0x44 airborne) then 0x089613C0; then
 * 0x08861848. */
SFA_FUNC(0895CF88, out76_13c0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5]) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        int air = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (air) { c->r[5] = 0xFFFFFFFBu; c->r[6] = 0x44; f_088823E0(c); }
        else { c->r[5] = 1; c->r[6] = 0x49; f_088823E0(c); }
        ARG(0) = c->r[16]; f_089613C0(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_089DBF94(Cpu *c);

/* (obj): its +83 timer: at the end the state (+4) on; else the +82 step on (mod 4), and on 0
 * 0x089DBF94 with 0 or 1 by 0x08821368's low bit. */
SFA_FUNC(089DA610, timer_flip_bf94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = (uint32_t)S8(ARG(0) + 1) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 1) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        c->r[5] = (uint32_t)S8(ARG(0)) + 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(ARG(0)) & 3;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        if (ARG(0) == 0) {
            c->r[17] = 1;
            f_08821368(c);
            ARG(0) = c->r[2] & 1;
            if (ARG(0) != 0) c->r[17] = 0;
            c->r[5] = c->r[17] & 0xFFFF;
            ARG(0) = c->r[16]; f_089DBF94(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


void f_0880B6CC(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);

/* (tail, s0 the cursor, s1 the menu, s2 the presses): with the bit set the page (+8 of the menu) val
 * and sound 0x38; the cursor's +40 from the 0x08A3E810 table at +45 * 3 + +46 when its 0x08A3E850
 * bit is in +16 (else -1); 0x08837690, 0x08887AFC and the end of frame; s0..s2 and ra restored. */
static void menu_bit_tail(Cpu *c, uint32_t mask, uint32_t val, uint32_t bs) {
    ARG(0) = c->r[18] & mask;
    int set = ARG(0) != 0;
    ARG(0) = val;
    if (set) {
        *H(c->r[17] + 8) = (uint16_t)ARG(0);
        ARG(0) = 0; c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = bs; f_0887C4CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 45);
    c->r[5] = (uint32_t)S8(c->r[16] + 46);
    c->r[6] = ARG(0) + ARG(0);
    ARG(0) += c->r[6];
    ARG(0) += c->r[5];
    c->r[5] = 0x08A3E850u;
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = ARG(0) + c->r[5];
    c->r[5] = *B(c->r[5]);
    c->r[7] = 1;
    c->r[5] = c->r[7] << (c->r[5] & 31);
    c->r[5] = c->r[6] & c->r[5];
    int on = c->r[5] != 0;
    c->r[5] = 0x08A40000u;
    if (on) {
        ARG(0) += ARG(0);
        c->r[5] += 0xFFFFE810u;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0));
        *H(c->r[16] + 40) = (uint16_t)ARG(0);
    } else {
        ARG(0) = 0xFFFFFFFFu;
        *H(c->r[16] + 40) = (uint16_t)ARG(0);
    }
    f_08837690(c);
    f_08887AFC(c);
    f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

SFA_FUNC(088D5080, menu_bit_tail_4) { menu_bit_tail(c, 4, 2, 0x088D50A0u); }

SFA_FUNC(088D50FC, menu_bit_tail_8a) { menu_bit_tail(c, 8, 1, 0x088D511Cu); }

SFA_FUNC(088D5178, menu_bit_tail_8b) { menu_bit_tail(c, 8, 2, 0x088D5198u); }

SFA_FUNC(088D51CC, menu_bit_tail_8c) { menu_bit_tail(c, 8, 2, 0x088D51ECu); }



void f_0880B6CC(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);

/* The cursor (s0) +40 from the 0x08A3E810 table at +45 * 3 + +46 when its 0x08A3E850 bit is in
 * +16 (else -1); then 0x08837690, 0x08887AFC and the end of frame; s0..s2 and ra restored. */
static void menu_cursor_end(Cpu *c) {
    c->r[5] = (uint32_t)S8(c->r[16] + 46);
    c->r[6] = ARG(0) + ARG(0);
    ARG(0) += c->r[6];
    ARG(0) += c->r[5];
    c->r[5] = 0x08A3E850u;
    c->r[6] = *W(c->r[16] + 16);
    c->r[5] = ARG(0) + c->r[5];
    c->r[5] = *B(c->r[5]);
    c->r[7] = 1;
    c->r[5] = c->r[7] << (c->r[5] & 31);
    c->r[5] = c->r[6] & c->r[5];
    int on = c->r[5] != 0;
    c->r[5] = 0x08A40000u;
    if (on) {
        ARG(0) += ARG(0);
        c->r[5] += 0xFFFFE810u;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0));
        *H(c->r[16] + 40) = (uint16_t)ARG(0);
    } else {
        ARG(0) = 0xFFFFFFFFu;
        *H(c->r[16] + 40) = (uint16_t)ARG(0);
    }
    f_08837690(c);
    f_08887AFC(c);
    f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (tail, s0 the cursor, s1 the menu, s2 the presses): the first bit sets page v1 (+8 of the menu),
 * else the second page v2, each with sound 0x38; then the cursor's end. */
static void menu_two_bits(Cpu *c, uint32_t m1, uint32_t v1, uint32_t b1, uint32_t m2, uint32_t v2,
                          uint32_t b2) {
    ARG(0) = c->r[18] & m1;
    int first = ARG(0) != 0;
    ARG(0) = c->r[18] & m2;
    if (first) {
        ARG(0) = v1;
        *H(c->r[17] + 8) = (uint16_t)ARG(0);
        ARG(0) = 0; c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = b1; f_0887C4CC(c);
    } else {
        int second = ARG(0) != 0;
        ARG(0) = v2;
        if (second) {
            *H(c->r[17] + 8) = (uint16_t)ARG(0);
            ARG(0) = 0; c->r[5] = 0x38;
            c->r[6] = 0xC0; c->r[31] = b2; f_0887C4CC(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 45);
    menu_cursor_end(c);
}

SFA_FUNC(088D50D0, menu_bits_4_8) { menu_two_bits(c, 4, 3, 0x088D50F4u, 8, 1, 0x088D511Cu); }

SFA_FUNC(088D514C, menu_bits_1_8) { menu_two_bits(c, 1, 4, 0x088D5170u, 8, 2, 0x088D5198u); }



void f_0880AEA8(Cpu *c);
void f_088EB338(Cpu *c);

/* (panel): the step (+128) on, +54 0x11, +88 set, +55 7, 0x088EB338 with the 0x08A3F4F8 row by
 * +92, +6/+10 from the 0x08A3F508 pair, flags and colours cleared, +136 0xFF, +137..+139 set and
 * 0x0880AEA8 (0, 0x08A3F50C, 0, 0x62, 6). */
SFA_FUNC(088EB3AC, panel_row_init) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 128) + 1;
    c->r[5] = 0x11;
    *B(c->r[16] + 128) = (uint8_t)ARG(0);
    *B(c->r[16] + 54) = (uint8_t)c->r[5];
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 1;
    ARG(0) = *B(c->r[16] + 92);
    c->r[5] = 7;
    *B(c->r[16] + 88) = (uint8_t)c->r[17];
    *B(c->r[16] + 55) = (uint8_t)c->r[5];
    c->r[5] = (ARG(0) << 4) + 0x08A3F4F8u;
    ARG(0) = 0x08A3F4F8u;
    *W(c->r[29] + 40) = c->r[31];
    ARG(0) = c->r[16]; f_088EB338(c);
    ARG(0) = (*B(c->r[16] + 92) << 2) + 0x08A3F508u;
    c->r[5] = *H(ARG(0));
    *H(c->r[16] + 6) = (uint16_t)c->r[5];
    c->r[6] = 9;
    ARG(0) = *H(ARG(0) + 2);
    *B(c->r[16] + 56) = (uint8_t)c->r[6];
    *H(c->r[16] + 10) = (uint16_t)ARG(0);
    *B(c->r[16] + 93) = 0;
    *B(c->r[16] + 3) = 0;
    *B(c->r[16] + 89) = (uint8_t)c->r[17];
    ARG(0) = 0xFF;
    *B(c->r[16] + 137) = (uint8_t)c->r[17];
    c->r[5] = 1;
    *B(c->r[16] + 136) = (uint8_t)ARG(0);
    *B(c->r[16] + 139) = (uint8_t)c->r[5];
    *B(c->r[16] + 140) = 0;
    static const uint8_t cleared[12] = { 51, 50, 49, 48, 45, 44, 43, 42, 39, 38, 37, 36 };
    for (int i = 0; i < 12; i++) *B(c->r[16] + cleared[i]) = 0;
    *B(c->r[16] + 138) = (uint8_t)c->r[5];
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = 0x62;
    c->r[8] = 6;
    c->r[5] = 0x08A3F50Cu; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_08833220(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (menu): on the 0x09525DF0 pad (+12|+20): with more than 6 entries (0x09525DCC) up/down steps the
 * cursor (0x09525DCF, 0..count/6) with 0x0887C4CC (0x38) on a change; button 2 (or with up to 6
 * entries) on 0x08833220 +6 cleared and 0x0887C4CC (0x2F), the cursor kept. */
SFA_FUNC(088D48E8, menu_cursor_page) {
    c->r[29] -= 0x20;
    c->r[7] = *W(0x09525DF0u);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[7] + 12);
    c->r[5] = *W(c->r[7] + 20);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x09525DA0u;
    c->r[6] = ARG(0) | c->r[5];
    c->r[5] = (uint32_t)S8(c->r[18] + 47);
    ARG(0) = (uint32_t)S8(c->r[18] + 44);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] &= 0xFFFF;
    c->r[17] = c->r[5];
    ARG(0) -= 1;
    *W(c->r[29] + 28) = c->r[31];
    if ((int32_t)ARG(0) < 0) ARG(0) = 0;
    c->r[8] = 6;
    DIV(c, ARG(0), c->r[8]);
    ARG(0) = c->lo;
    {
        int one = ARG(0) == 0;
        c->r[8] = c->r[6] & 2;
        if (one) {
            ARG(0) = c->r[7]; f_08833220(c);
            if (c->r[2] != 0) {
                *H(c->r[16] + 6) = 0;
                ARG(0) = 0;
                c->r[5] = 0x2F; c->r[6] = 0xC0; f_0887C4CC(c);
            }
            *B(c->r[18] + 47) = (uint8_t)c->r[17];
            goto done;
        }
    }
    {
        int up = c->r[8] != 0;
        c->r[6] &= 1;
        if (up) {
            ARG(0) = c->r[5] - 1;
            *B(c->r[18] + 47) = (uint8_t)ARG(0);
            c->r[5] = (uint32_t)S8(c->r[18] + 47);
            if ((int32_t)c->r[5] < 0) {
                *B(c->r[18] + 47) = 0;
                c->r[5] = (uint32_t)S8(c->r[18] + 47);
            }
            int same = c->r[17] == c->r[5];
            ARG(0) = 0;
            if (!same) { c->r[5] = 0x38; c->r[6] = 0xC0; f_0887C4CC(c); }
            goto done;
        }
    }
    {
        int down = c->r[6] != 0;
        c->r[5] += 1;
        if (down) {
            *B(c->r[18] + 47) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[18] + 47);
            c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (c->r[6] != 0) {
                *B(c->r[18] + 47) = (uint8_t)ARG(0);
                c->r[5] = (uint32_t)S8(c->r[18] + 47);
            }
            int same = c->r[17] == c->r[5];
            ARG(0) = 0;
            if (!same) { c->r[5] = 0x38; c->r[6] = 0xC0; f_0887C4CC(c); }
            goto done;
        }
    }
    ARG(0) = c->r[7]; f_08833220(c);
    if (c->r[2] != 0) {
        *H(c->r[16] + 6) = 0;
        ARG(0) = 0;
        c->r[5] = 0x2F; c->r[6] = 0xC0; f_0887C4CC(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_0880B6CC(Cpu *c);
void f_088331E4(Cpu *c);
void f_08833220(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D4CC8(Cpu *c);

/* (screen, b): step 0 waits for 0x0950FF4A 2 (then on, 0x088D4CC8); step 1 on the 0x09525DF0 pad:
 * cancel (0x08833220) back with 0x0887C4CC (0x2F); confirm (0x088331E4) 0x0887C4CC (0x39) and by
 * 0x0950FF48 step 6 or back; up/down 0x0887C4CC (0x38) flips 0x0950FF48; then 0x088D4CC8; always
 * 0x08837690, 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(088D4B3C, yes_no_screen) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *H(c->r[17] + 6);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = c->r[5];
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = (int32_t)ARG(0) < 2;
        c->r[19] = 0x09520000u;
        if (ARG(0) == 0) goto tail;
        ARG(0) = *W(c->r[19] + 24048); f_08833220(c);
        c->r[18] = 0x0950FF40u;
        if (c->r[2] != 0) {
            ARG(0) = 1;
            *H(c->r[17] + 4) = (uint16_t)ARG(0);
            *H(c->r[17] + 6) = 0;
            *B(c->r[18] + 10) = 0;
            ARG(0) = 0;
            c->r[5] = 0x2F; c->r[6] = 0xC0; f_0887C4CC(c);
            ARG(0) = c->r[17];
            goto draw;
        }
        ARG(0) = *W(c->r[19] + 24048);
        c->r[5] = 0; f_088331E4(c);
        {
            int ok = c->r[2] != 0;
            ARG(0) = 0;
            if (ok) {
                c->r[5] = 0x39; c->r[6] = 0xC0; f_0887C4CC(c);
                ARG(0) = *B(c->r[18] + 8);
                int no = ARG(0) != 0;
                ARG(0) = 1;
                if (!no) {
                    ARG(0) = 6;
                    *H(c->r[17] + 2) = (uint16_t)ARG(0);
                    *H(c->r[17] + 12) = 0;
                    *H(c->r[17] + 10) = 0;
                    *H(c->r[17] + 8) = 0;
                    *H(c->r[17] + 6) = 0;
                    *H(c->r[17] + 4) = 0;
                } else {
                    *H(c->r[17] + 4) = (uint16_t)ARG(0);
                    *H(c->r[17] + 6) = 0;
                    *B(c->r[18] + 10) = 0;
                }
                ARG(0) = c->r[17];
                goto draw;
            }
        }
        ARG(0) = *W(c->r[19] + 24048);
        ARG(0) = *W(ARG(0) + 12) & 0xC;
        {
            int none = ARG(0) == 0;
            ARG(0) = c->r[17];
            if (none) goto draw;
        }
        ARG(0) = 0;
        c->r[5] = 0x38; c->r[6] = 0xC0; f_0887C4CC(c);
        ARG(0) = *B(c->r[18] + 8) ^ 1;
        *B(c->r[18] + 8) = (uint8_t)ARG(0);
        ARG(0) = c->r[17];
draw:
        c->r[5] = c->r[16];
        c->r[6] = c->r[18]; f_088D4CC8(c);
        goto tail;
    }
    if ((int32_t)ARG(0) < 0) goto tail;
    c->r[18] = 0x0950FF40u;
    c->r[6] = *B(c->r[18] + 10);
    c->r[5] = 2;
    {
        int wait = c->r[6] != c->r[5];
        ARG(0) += 1;
        if (wait) goto tail;
    }
    *H(c->r[17] + 6) = (uint16_t)ARG(0);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16];
    c->r[6] = c->r[18]; f_088D4CC8(c);
tail:
    f_08837690(c);
    f_08887AFC(c);
    f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0888A8DC(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c);
void f_089FBA04(Cpu *c);

/* One 0888A740 scale step: 0x089FB928 (a0), 0x089FB6A8 (v0, v1, s2, s3) and 0x089FBA04 (v0, v1);
 * the ras are the three calls'. */
static void scale_step(Cpu *c, uint32_t ra1, uint32_t ra2, uint32_t ra3) {
    c->r[31] = ra1; f_089FB928(c);
    c->r[5] = c->r[3];
    c->r[7] = c->r[19];
    c->r[6] = c->r[18];
    ARG(0) = c->r[2]; c->r[31] = ra2; f_089FB6A8(c);
    c->r[5] = c->r[3];
    ARG(0) = c->r[2]; c->r[31] = ra3; f_089FBA04(c);
}

/* (a): +128 counted on, the start bytes and halves set (+1 1 - +92, the +36..+51 and +136 0xFF),
 * 0x0888A8DC with the 0x08A26A48 row by 0x092E1228's +79, +12/+24 -4 and +14/+26 0x78, then +12,
 * +14 and +6 each scaled on (by 0x08A26B18/0x08A26B1C). */
SFA_FUNC(0888A740, ui_item_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 128) + 1;
    *B(c->r[16] + 128) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = *B(c->r[16] + 92);
    c->r[6] = 7;
    *B(c->r[16] + 93) = 1;
    c->r[7] = 1;
    *B(c->r[16] + 55) = 7;
    ARG(0) = 1 - ARG(0);
    *B(c->r[16] + 1) = (uint8_t)ARG(0);
    *B(c->r[16] + 3) = 0;
    *B(c->r[16] + 54) = 0x12;
    *B(c->r[16] + 88) = 1;
    *B(c->r[16] + 89) = 1;
    *B(c->r[16] + 137) = 1;
    {
        static const uint8_t ff[] = { 136, 51, 50, 49, 48, 45, 44, 43, 42, 39, 38, 37, 36 };
        for (unsigned i = 0; i < sizeof ff; i++) *B(c->r[16] + ff[i]) = 0xFF;
    }
    *H(c->r[16] + 6) = 0x38;
    *H(c->r[16] + 10) = 0x54;
    *B(c->r[16] + 56) = 0;
    *B(c->r[16] + 138) = 1;
    ARG(0) = (uint32_t)S8(0x092E1228u + 79) << 4;
    c->r[5] = ARG(0) + 0x08A26A48u;
    *W(c->r[29] + 20) = c->r[18];
    *W(c->r[29] + 24) = c->r[19];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_0888A8DC(c);
    *H(c->r[16] + 12) = 0xFFFC;
    *H(c->r[16] + 24) = 0xFFFC;
    c->r[5] = (uint32_t)S16(c->r[16] + 12);
    *H(c->r[16] + 14) = 0x78;
    *H(c->r[16] + 26) = 0x78;
    ARG(0) = c->r[5]; f_089FB928(c);
    ARG(0) = 0x08A20000u;
    c->r[19] = *W(0x08A26B1Cu);
    c->r[18] = *W(0x08A26B18u);
    c->r[5] = c->r[3];
    c->r[7] = c->r[19];
    c->r[6] = c->r[18];
    ARG(0) = c->r[2]; f_089FB6A8(c);
    c->r[5] = c->r[3];
    ARG(0) = c->r[2]; f_089FBA04(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 14);
    *H(c->r[16] + 12) = (uint16_t)c->r[2];
    scale_step(c, 0x0888A86Cu, 0x0888A880u, 0x0888A88Cu);
    ARG(0) = (uint32_t)S16(c->r[16] + 6);
    *H(c->r[16] + 14) = (uint16_t)c->r[2];
    scale_step(c, 0x0888A898u, 0x0888A8ACu, 0x0888A8B8u);
    *H(c->r[16] + 6) = (uint16_t)c->r[2];
    c->r[16] = *W(c->r[29] + 16);
    c->r[18] = *W(c->r[29] + 20);
    c->r[19] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08833220(Cpu *c);
void f_0887C4CC(Cpu *c);

/* The 088D465C cue: 0x0887C4CC (0, 0x38, 0xC0). */
static void stat_cue(Cpu *c, uint32_t ra) {
    ARG(0) = 0;
    c->r[5] = 0x38;
    c->r[6] = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* (a): the stat editor at 0x09525DA0 (pad 0x09525DF0's +12/+20): down/up move the row +43 over
 * 0..4 with wrap; right raises the row's +0x14 value by one within the 0x08A3E870 limit (column
 * +42) and spends 2/3/4 points (+4, by the new value against 101/121), left lowers it (not below
 * the +0x1E floor) and gives them back within +8; else 0x08833220 (the pad) cancels (+6 0,
 * 0x0887C4CC 0x2F). Each move cues 0x38. */
SFA_FUNC(088D465C, stat_points_edit) {
    c->r[29] -= 0x20;
    c->r[7] = *W(0x09525DF0u);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[7] + 12);
    c->r[5] = *W(c->r[7] + 20);
    c->r[8] = 0x09520000u;
    c->r[6] = (ARG(0) | c->r[5]) & 0xFFFF;
    ARG(0) = 0x09525DA0u;
    c->r[8] = c->r[6] & 0x4;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = ARG(0) + 0x14;
    if (c->r[8] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 43) + 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 43) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        c->r[5] = (int32_t)c->r[5] < 5;
        if (c->r[5] == 0) *B(ARG(0) + 43) = 0;
        stat_cue(c, 0x088D46C8u);
        goto out;
    }
    c->r[8] = c->r[6] & 0x8;
    if (c->r[8] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 43) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 43) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 24);
        int ok = (int32_t)c->r[5] >= 0;
        c->r[5] = 4;
        if (!ok) *B(ARG(0) + 43) = 4;
        stat_cue(c, 0x088D470Cu);
        goto out;
    }
    c->r[8] = c->r[6] & 0x1;
    c->r[6] &= 0x2;
    if (c->r[8] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 42);
        c->r[7] = (uint32_t)S8(ARG(0) + 43);
        c->r[6] = c->r[6] + (c->r[6] << 2) + c->r[7];
        c->r[8] = c->r[6] + c->r[6];
        c->r[7] += c->r[7];
        c->r[9] = 0x08A3E870u;
        c->r[6] = c->r[5] + c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6]);
        c->r[9] = (uint32_t)S16(c->r[8] + c->r[9] + 10);
        c->r[7] += 1;
        c->r[8] = 2;
        c->r[10] = (int32_t)c->r[7] < 101;
        c->r[5] = *W(ARG(0) + 4);
        if (c->r[10] == 0) {
            c->r[8] = 4;
            c->r[10] = (int32_t)c->r[7] < 121;
            if (c->r[10] != 0) c->r[8] = 3;
        }
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[8];
        {
            int short_ = c->r[5] != 0;
            c->r[5] = (int32_t)c->r[9] < (int32_t)c->r[7];
            if (short_) goto out;
        }
        {
            int over = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (over) goto out;
        }
        *H(c->r[6]) = (uint16_t)c->r[7];
        c->r[6] = *W(c->r[5] + 4) - c->r[8];
        ARG(0) = 0;
        *W(c->r[5] + 4) = c->r[6];
        c->r[5] = 0x38;
        c->r[6] = 0xC0; f_0887C4CC(c);
        goto out;
    }
    if (c->r[6] != 0) {
        c->r[9] = (uint32_t)S8(ARG(0) + 43);
        c->r[8] = 2;
        c->r[9] += c->r[9];
        c->r[6] = c->r[5] + c->r[9];
        c->r[7] = (uint32_t)S16(c->r[6]) - 1;
        c->r[10] = (int32_t)c->r[7] < 100;
        c->r[5] = *W(ARG(0) + 4);
        if (c->r[10] == 0) {
            c->r[8] = 4;
            c->r[10] = (int32_t)c->r[7] < 120;
            if (c->r[10] != 0) c->r[8] = 3;
        }
        c->r[10] = *W(ARG(0) + 8);
        c->r[5] += c->r[8];
        c->r[5] = (int32_t)c->r[10] < (int32_t)c->r[5];
        {
            int full = c->r[5] != 0;
            c->r[5] = ARG(0) + 0x1E;
            if (full) goto out;
        }
        c->r[5] = (uint32_t)S16(c->r[5] + c->r[9]);
        c->r[5] = (int32_t)c->r[7] < (int32_t)c->r[5];
        {
            int floor_ = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (floor_) goto out;
        }
        *H(c->r[6]) = (uint16_t)c->r[7];
        c->r[6] = *W(c->r[5] + 4) + c->r[8];
        ARG(0) = 0;
        *W(c->r[5] + 4) = c->r[6];
        c->r[5] = 0x38;
        c->r[6] = 0xC0; f_0887C4CC(c);
        goto out;
    }
    ARG(0) = c->r[7]; f_08833220(c);
    if (c->r[2] == 0) goto out;
    *H(c->r[16] + 6) = 0;
    ARG(0) = 0;
    c->r[5] = 0x2F;
    c->r[6] = 0xC0; f_0887C4CC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08814670(Cpu *c);
void f_08821F9C(Cpu *c);
void f_088D43BC(Cpu *c);
void f_088D4DE8(Cpu *c);
void f_089E0B64(Cpu *c);

/* (a): the stat editor start for the side by +53 bit 0 (its pad to 0x09525DF0, its +784 record
 * r), 0x08814670; the first frame the 0x08A3E8D8 defaults by r's +2 to the editor rows (+20..+28
 * and +30..+38) and r's +38..+46, the column +42, 1000 points, the rest cleared, the editor's
 * record r, 0x088D43BC, +8 and +16 from 0x08A05AA0; after it the page on, the fade by r's +2
 * (0x089E0B64) and 0x08821F9C, 0x088D4DE8. */
SFA_FUNC(088D4430, stat_edit_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 53);
    c->r[5] = 0x08E70000u;
    c->r[6] = ARG(0) & 0x1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[6] != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    *W(0x09525DF0u) = ARG(0);
    ARG(0) = 0x092E0000u;
    c->r[17] = *W((c->r[6] != 0 ? 0x092E3EA0u : 0x092E4338u) + 784);
    f_08814670(c);
    ARG(0) = *H(c->r[16] + 6);
    {
        int later = ARG(0) != 0;
        ARG(0) += 1;
        if (later) {
            ARG(0) = *H(c->r[16] + 4);
            *H(c->r[16] + 6) = 0;
            ARG(0) += 1;
            *H(c->r[16] + 4) = (uint16_t)ARG(0);
            *H(c->r[16] + 8) = 0;
            *H(c->r[16] + 10) = 0;
            *H(c->r[16] + 12) = 0;
            c->r[16] = (uint32_t)S8(c->r[17] + 2);
            if ((int32_t)c->r[16] < 0) {
                ARG(0) = 0xFF800000u;
                c->r[5] = ARG(0);
                c->r[6] = 0xFF100000u; f_089E0B64(c);
            } else if (c->r[16] == 0) {
                ARG(0) = 0xFF008000u;
                c->r[5] = ARG(0);
                c->r[6] = 0xFF001000u; f_089E0B64(c);
            } else {
                ARG(0) = 0xFF000080u;
                c->r[5] = ARG(0);
                c->r[6] = 0xFF000010u; f_089E0B64(c);
            }
            f_08821F9C(c);
            f_088D4DE8(c);
            goto out;
        }
    }
    *H(c->r[16] + 6) = (uint16_t)ARG(0);
    c->r[5] = 0x08A3E8D8u;
    c->r[6] = 0x09520000u;
    c->r[16] = 0x09525DA0u;
    for (int i = 0; i < 5; i++) {
        c->r[7] = (uint32_t)S8(c->r[17] + 2);
        ARG(0) = (uint32_t)S8(c->r[7] + (c->r[7] << 2) + c->r[5] + 5 + i);
        *H(c->r[16] + 20 + 2 * i) = (uint16_t)ARG(0);
        *H(c->r[16] + 30 + 2 * i) = (uint16_t)ARG(0);
        *H(c->r[17] + 38 + 2 * i) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 2);
    c->r[5] = 0x3E8;
    *B(c->r[16] + 42) = (uint8_t)ARG(0);
    *W(c->r[16] + 4) = 0x3E8;
    *B(c->r[16] + 43) = 0;
    *W(c->r[16] + 12) = 0;
    *B(c->r[16] + 44) = 0;
    *B(c->r[16] + 45) = 0;
    *B(c->r[16] + 46) = 0;
    *B(c->r[16] + 47) = 0;
    *W(c->r[6] + 23968) = c->r[17]; f_088D43BC(c);
    ARG(0) = *W(c->r[16] + 4);
    c->r[5] = 0x08A058A0u;
    *W(c->r[16] + 8) = ARG(0);
    ARG(0) = *W(c->r[5] + 512);
    *W(c->r[16] + 16) = ARG(0);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0880A6CC(Cpu *c);
void f_08813770(Cpu *c);
void f_08814ED8(Cpu *c);
void f_088157A0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823338(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_08887AFC(Cpu *c);
void f_08891DF0(Cpu *c);
void f_08892658(Cpu *c);
void f_08892A58(Cpu *c);
void f_088969BC(Cpu *c);
void f_088D5E7C(Cpu *c);
void f_088E336C(Cpu *c);
void f_088E3604(Cpu *c);
void f_089E11C8(Cpu *c);

/* The 088308B0 page on: +6 cleared, +4 on (twice with the side's +472), else unless 0x088D5E7C
 * the two 0x08823338 (0x10, 0/1) rows. */
static void result_page_on(Cpu *c, uint32_t ra) {
    *H(c->r[18] + 6) = 0;
    ARG(0) += 1;
    *H(c->r[18] + 4) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 472);
    if (ARG(0) != 0) {
        ARG(0) = *H(c->r[18] + 4) + 1;
        *H(c->r[18] + 4) = (uint16_t)ARG(0);
        ARG(0) = 0x08A00000u;
        return;
    }
    c->r[31] = ra; f_088D5E7C(c);
    {
        int skip = c->r[2] != 0;
        ARG(0) = 0x08A00000u;
        if (skip) return;
    }
    ARG(0) = 0x10;
    c->r[5] = 0; c->r[31] = ra + 0x14; f_08823338(c);
    ARG(0) = 0x10;
    c->r[5] = 1; c->r[31] = ra + 0x20; f_08823338(c);
    ARG(0) = 0x08A00000u;
}

/* (a, b): the result screen. Unless 0x088E3604: on the first frame (+6 0) the screen set up
 * (0x08813770, 0x08814ED8, 0x0887C6E4 0x132, +20 0x4B0 or 0x1E0 by 0x088D5E7C, b's +102,
 * 0x088E336C, 0x089E11C8, 0x088969BC, the six 0x08823338 rows; for mode +114 7 the 0x10/3 row,
 * two 0x08822EAC 0x98 pieces and +6 1; else +4 on, the 0x10 rows, the two winners' banners
 * (0x98, 5 on a double streak else +337 + 3) and three plus one pieces for each of b's +112/+116)
 * and 0x088157A0. Later, for the side by +53 and the 0x092E1277 mode: the select step (+340 by
 * 0x08892A58 / 0x08891DF0, or by +10 0x08892A58 / 0x08892658) and the page on; then the
 * 0x0880A6CC title (0x089FE0D0), 0x08837690 and 0x08887AFC. */
SFA_FUNC(088308B0, result_screen_steps) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = c->r[5];
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    c->r[18] = ARG(0); f_088E3604(c);
    if (c->r[2] == 0) goto out;
    ARG(0) = *H(c->r[18] + 6);
    if (ARG(0) != 0) { ARG(0) = (uint32_t)S8(c->r[18] + 53); goto later; }
    f_08813770(c);
    f_08814ED8(c);
    ARG(0) = 0x132; f_0887C6E4(c);
    *H(c->r[18] + 22) = 0;
    ARG(0) = 0x08B00000u;
    *H(c->r[18] + 6) = 0;
    *B(ARG(0) + 7988) = 0;
    ARG(0) = 0x4B0;
    *H(c->r[18] + 20) = 0x4B0; f_088D5E7C(c);
    ARG(0) = 0x1E0;
    if (c->r[2] != 0) *H(c->r[18] + 20) = 0x1E0;
    *H(c->r[17] + 102) = 0;
    ARG(0) = c->r[18];
    c->r[5] = 0; f_088E336C(c);
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(ARG(0) + 32);
    ARG(0) = 0x092E0000u;
    c->r[6] = 0x200;
    ARG(0) = 0x092DF980u; f_089E11C8(c);
    ARG(0) = 0x68D;
    c->r[5] = 0;
    c->r[6] = 4; f_088969BC(c);
    {
        static const uint8_t rows[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
        for (int i = 0; i < 6; i++) {
            ARG(0) = 6;
            c->r[5] = rows[i]; c->r[31] = 0x0883096Cu + 12 * i; f_08823338(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 114);
    c->r[5] = 7;
    {
        int other = ARG(0) != c->r[5];
        ARG(0) = 0x10;
        if (!other) {
            c->r[5] = 3; f_08823338(c);
            ARG(0) = 0x98;
            c->r[5] = 0; f_08822EAC(c);
            c->r[16] = 1;
            ARG(0) = 0x98;
            c->r[5] = 1; f_08822EAC(c);
            *H(c->r[18] + 6) = (uint16_t)c->r[16];
            goto finish;
        }
    }
    ARG(0) = *H(c->r[18] + 4) + 1;
    *H(c->r[18] + 4) = (uint16_t)ARG(0); f_088D5E7C(c);
    {
        int skip = c->r[2] != 0;
        ARG(0) = 0x10;
        if (!skip) {
            c->r[5] = 0; f_08823338(c);
            ARG(0) = 0x10;
            c->r[5] = 1; f_08823338(c);
        }
    }
    c->r[16] = *W(c->r[17] + 112);
    ARG(0) = (uint32_t)S16(c->r[16] + 426);
    c->r[17] = *W(c->r[17] + 116);
    if (ARG(0) == 0 && (ARG(0) = (uint32_t)S16(c->r[17] + 426), ARG(0) == 0)) {
        ARG(0) = 0x98;
        c->r[5] = 5; f_08822EAC(c);
    } else {
        ARG(0) = 0x98;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        c->r[5] = (c->r[5] + 3) & 0xFF; f_08822EAC(c);
    }
    for (int side = 0; side < 2; side++) {
        uint32_t who = side ? c->r[17] : c->r[16];
        uint32_t base = side ? 0x08830A94u : 0x08830A60u;
        c->r[18] = 0;
        do {
            ARG(0) = 0x98;
            c->r[5] = 2; c->r[31] = base; f_08822EAC(c);
            *B(c->r[2] + 10) = (uint8_t)c->r[18];
            c->r[18] += 1;
            ARG(0) = (int32_t)c->r[18] < 3;
            *W(c->r[2] + 92) = who;
        } while (ARG(0) != 0);
        ARG(0) = 0x98;
        c->r[5] = 6; c->r[31] = base + 0x20; f_08822EAC(c);
        *W(c->r[2] + 92) = who;
    }
finish:
    f_088157A0(c);
    goto out;
later:
    c->r[5] = 0x092E0000u;
    c->r[6] = ARG(0) & 0x1;
    c->r[5] = (uint32_t)S8(0x092E1228u + 79);
    ARG(0) = 5;
    c->r[16] = c->r[6] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[6] = 4;
    if (c->r[5] == 0 || c->r[5] == c->r[6] || c->r[5] == ARG(0)) {
        ARG(0) = *H(c->r[18] + 10);
        if (ARG(0) != 0) { ARG(0) = *H(c->r[18] + 4); result_page_on(c, 0x08830C14u); goto title; }
        f_08892A58(c);
        {
            int none = c->r[2] == 0;
            ARG(0) = c->r[18];
            if (none) {
                c->r[5] = c->r[17]; f_08892658(c);
                ARG(0) = 0x08A00000u;
                goto title;
            }
        }
        ARG(0) = *H(c->r[18] + 10) + 1;
        *H(c->r[18] + 10) = (uint16_t)ARG(0);
        ARG(0) = 0x08A00000u;
        goto title;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 340);
    if (ARG(0) != 0) { ARG(0) = *H(c->r[18] + 4); result_page_on(c, 0x08830B7Cu); goto title; }
    f_08892A58(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 340) + 1;
        *B(c->r[16] + 340) = (uint8_t)ARG(0);
        ARG(0) = 0x08A00000u;
        goto title;
    }
    ARG(0) = c->r[16]; f_08891DF0(c);
    ARG(0) = 0x08A00000u;
title:
    c->r[5] = 2;
    c->r[6] = 0x58;
    c->r[7] = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE0D0u; f_0880A6CC(c);
    f_08837690(c);
    f_08887AFC(c);
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}


void f_088331E4(Cpu *c);
void f_08833220(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_088D4870(Cpu *c);

/* (a): the stat editor cursor: up/down move the row +46 (0..2 left of column 8, 0..1 right of
 * it), left/right the column +45 (0..8, the row cut back past cell 25), each cueing 0x38 when it
 * moved; a 0x088331E4 confirm buys (0x39) or sells back (0x2F) the cell's 0x08A3E850 upgrade
 * (cost 0x08A3E810, points +4, owned +12; buying needs the points and fewer than 12 at +44),
 * then 0x088D4870; else 0x08833220 cancels (+6 0, 0x2F). */
SFA_FUNC(088D5310, stat_cursor_buy) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 0x09520000u;
    ARG(0) = *W(c->r[17] + 24048);
    c->r[5] = *W(ARG(0) + 12);
    c->r[6] = *W(ARG(0) + 20);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x09525DA0u;
    c->r[5] = (c->r[5] | c->r[6]) & 0xFFFF;
    c->r[6] = (uint32_t)S8(c->r[18] + 45);
    c->r[8] = (uint32_t)S8(c->r[18] + 46);
    c->r[7] = c->r[6];
    c->r[10] = c->r[5] & 0x8;
    *W(c->r[29] + 28) = c->r[31];
    c->r[9] = c->r[8];
    if (c->r[10] != 0) {
        ARG(0) = c->r[8] - 1;
        *B(c->r[18] + 46) = (uint8_t)ARG(0);
        c->r[8] = (uint32_t)S8(c->r[18] + 46);
        if ((int32_t)c->r[8] < 0) {
            *B(c->r[18] + 46) = 0;
            c->r[8] = (uint32_t)S8(c->r[18] + 46);
        }
        int same = c->r[9] == c->r[8];
        ARG(0) = 0;
        if (same) goto out;
        c->r[5] = 0x38;
        c->r[6] = 0xC0; f_0887C4CC(c);
        goto out;
    }
    c->r[10] = c->r[5] & 0x4;
    if (c->r[10] != 0) {
        ARG(0) = c->r[8] + 1;
        *B(c->r[18] + 46) = (uint8_t)ARG(0);
        ARG(0) = (int32_t)c->r[6] < 8;
        c->r[8] = (uint32_t)S8(c->r[18] + 46);
        if (ARG(0) != 0) {
            ARG(0) = (int32_t)c->r[8] < 3;
            int ok = ARG(0) != 0;
            ARG(0) = 2;
            if (!ok) *B(c->r[18] + 46) = 2;
        } else {
            ARG(0) = (int32_t)c->r[8] < 2;
            int ok = ARG(0) != 0;
            ARG(0) = 1;
            if (!ok) *B(c->r[18] + 46) = 1;
        }
        ARG(0) = (uint32_t)S8(c->r[18] + 46);
        int same = c->r[9] == ARG(0);
        ARG(0) = 0;
        if (same) goto out;
        c->r[5] = 0x38;
        c->r[6] = 0xC0; f_0887C4CC(c);
        goto out;
    }
    c->r[10] = c->r[5] & 0x2;
    c->r[5] &= 0x1;
    if (c->r[10] != 0) {
        ARG(0) = c->r[6] - 1;
        *B(c->r[18] + 45) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[18] + 45);
        if ((int32_t)c->r[6] < 0) {
            *B(c->r[18] + 45) = 0;
            c->r[6] = (uint32_t)S8(c->r[18] + 45);
        }
        int same = c->r[7] == c->r[6];
        ARG(0) = 0;
        if (same) goto out;
        c->r[5] = 0x38;
        c->r[6] = 0xC0; f_0887C4CC(c);
        goto out;
    }
    if (c->r[5] != 0) {
        ARG(0) = c->r[6] + 1;
        *B(c->r[18] + 45) = (uint8_t)ARG(0);
        c->r[6] = (uint32_t)S8(c->r[18] + 45);
        ARG(0) = (int32_t)c->r[6] < 9;
        {
            int ok = ARG(0) != 0;
            ARG(0) = c->r[6] + c->r[6];
            if (!ok) {
                ARG(0) = 8;
                *B(c->r[18] + 45) = 8;
                c->r[6] = (uint32_t)S8(c->r[18] + 45);
                ARG(0) = c->r[6] + c->r[6];
            }
        }
        ARG(0) = (int32_t)(c->r[6] + ARG(0) + c->r[8]) < 26;
        {
            int ok = ARG(0) != 0;
            ARG(0) = 1;
            if (!ok) *B(c->r[18] + 46) = 1;
        }
        {
            int moved = c->r[7] != c->r[6];
            ARG(0) = 0;
            if (!moved) {
                ARG(0) = (uint32_t)S8(c->r[18] + 46);
                if (c->r[9] == ARG(0)) goto out;
                ARG(0) = 0;
            }
        }
        c->r[5] = 0x38;
        c->r[6] = 0xC0; f_0887C4CC(c);
        goto out;
    }
    c->r[5] = 0; f_088331E4(c);
    if (c->r[2] == 0) {
        ARG(0) = *W(c->r[17] + 24048); f_08833220(c);
        if (c->r[2] == 0) goto out;
        *H(c->r[16] + 6) = 0;
        ARG(0) = 0;
        c->r[5] = 0x2F;
        c->r[6] = 0xC0; f_0887C4CC(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 45);
    c->r[5] = (uint32_t)S8(c->r[18] + 46);
    c->r[6] = ARG(0) + ARG(0);
    ARG(0) = ARG(0) + c->r[6] + c->r[5];
    c->r[6] = 0x08A3E810u;
    c->r[5] = ARG(0) + ARG(0) + c->r[6];
    c->r[6] = 0x08A3E850u;
    c->r[5] = (uint32_t)S16(c->r[5]);
    c->r[6] = ARG(0) + c->r[6];
    c->r[7] = *W(c->r[18] + 16);
    ARG(0) = c->r[5] & 0xFFFF;
    c->r[5] = *B(c->r[6]);
    c->r[6] = 1;
    c->r[5] = c->r[6] << (c->r[5] & 31);
    c->r[6] = c->r[7] & c->r[5];
    if (c->r[6] != 0) {
        c->r[6] = *W(c->r[18] + 12);
        c->r[8] = c->r[6] & c->r[5];
        c->r[7] = *W(c->r[18] + 4);
        if (c->r[8] != 0) {
            c->r[5] = c->r[6] ^ c->r[5];
            ARG(0) = c->r[7] + ARG(0);
            *W(c->r[18] + 12) = c->r[5];
            *W(c->r[18] + 4) = ARG(0);
            ARG(0) = 0;
            c->r[5] = 0x2F;
            c->r[6] = 0xC0; f_0887C4CC(c);
        } else {
            c->r[8] = (int32_t)c->r[7] < (int32_t)ARG(0);
            if (c->r[8] == 0) {
                c->r[8] = (uint32_t)S8(c->r[18] + 44);
                c->r[8] = (int32_t)c->r[8] < 12;
                int full = c->r[8] == 0;
                c->r[5] = c->r[6] ^ c->r[5];
                if (!full) {
                    ARG(0) = c->r[7] - ARG(0);
                    *W(c->r[18] + 12) = c->r[5];
                    *W(c->r[18] + 4) = ARG(0);
                    ARG(0) = 0;
                    c->r[5] = 0x39;
                    c->r[6] = 0xC0; f_0887C4CC(c);
                }
            }
        }
    }
    ARG(0) = c->r[18]; f_088D4870(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08876678(Cpu *c);
void f_08876744(Cpu *c);

/* A call to fn in a fresh frame of `size` bytes keeping ra at `at`. */
static void framed_call_tails536(Cpu *c, uint32_t size, uint32_t at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + at);
    c->r[29] += size;
}

SFA_FUNC(089A5518, call_76678_f) { framed_call_tails536(c, 0x20, 16, f_08876678, 0x089A5528u); }

SFA_FUNC(089A5534, call_76744_f) { framed_call_tails536(c, 0x20, 16, f_08876744, 0x089A5544u); }



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DC78(Cpu *c);
void f_0887E14C(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* The landing step: with +73 set the step bytes +4..+7 become 1, 0, 3, 1. */
static void land_steps(uint32_t x) {
    if (S8(x + 73) == 0) return;
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 3;
    *B(x + 7) = 1;
}

/* (x): the +82 timer down; at 0 the landing steps and 0x0886DC78, else 0x08861848. */
static void timer82_land(Cpu *c, uint32_t ra_land, uint32_t ra_run) {
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    int done = c->r[5] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        land_steps(ARG(0));
        if (c->r[5] != 0) { c->r[5] = 1; c->r[6] = 3; } else c->r[5] = 1;
    }
    ra20_pick(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

/* (x): the byte timer +82 down; at 0 the landing (+4 1 with +73 set; +5 0, +6 3, +7 1) and
 * 0x0886DC78, else 0x08861848. */
SFA_FUNC(0895D010, timer82b_land) {
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    *B(ARG(1)) = (uint8_t)ARG(2);
    int done = (int8_t)ARG(2) == 0;
    if (done) {
        ARG(2) = (uint32_t)S8(ARG(0) + 73);
        ARG(1) = 1;
        if (ARG(2) != 0) *B(ARG(0) + 4) = 1;
        ARG(2) = 3;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 3;
        *B(ARG(0) + 7) = 1;
    }
    ra20_pick(c, done, f_08861848, 0x0895D040u, f_0886DC78, 0x0895D06Cu);
}

SFA_FUNC(089A395C, timer82_land_r) { timer82_land(c, 0x089A39B8u, 0x089A3984u); }

/* (x): a +77 is cleared through 0x0887E14C; then a hit (+75) runs 0x0886469C, else
 * 0x08861848. */
SFA_FUNC(089A3A60, flag77_then_hit) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x089A3A84u); }
    if (S8(x + 75) < 0) call_x(c, x, f_0886469C, 0x089A3A98u);
    else call_x(c, x, f_08861848, 0x089A3AA8u);
    frame_x_out(c);
}



void f_0883DF50(Cpu *c);

/* (m): the camera hand-over by +12: 0 copies the 0x09525DA0 view (+20..+28, +12) into its
 * target (+38..+46, +24 / +28, +58 1) and sets +12 1, +10 0; 1 runs 0x0883DF50 (0); later ones
 * reset (+2 6, +4..+12 0). */
SFA_FUNC(088D4A38, camera_handover) {
    c->r[29] -= 0x20;
    uint32_t m = ARG(0);
    ARG(2) = (uint32_t)S16(m + 12);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 1;
    if (ARG(2) == 0) {
        *H(m + 12) = 1;
        ARG(3) = 0x09525DA0u;
        ARG(2) = *W(0x09525DA0u);
        uint32_t src = ARG(3), dst = ARG(2);
        for (int k = 0; k < 5; k++) *H(dst + 38 + 2 * k) = (uint16_t)S16(src + 20 + 2 * k);
        c->r[8] = (uint32_t)S16(src + 28);
        ARG(3) = *W(src + 12);
        *B(dst + 58) = 1;
        *W(dst + 24) = ARG(3);
        *W(dst + 28) = ARG(3);
        *H(m + 10) = 0;
    } else if (ARG(2) == 1) {
        ARG(1) = 6;
        ARG(0) = 0; f_0883DF50(c);
    } else {
        ARG(1) = 6;
        *H(m + 2) = 6;
        *H(m + 12) = 0;
        *H(m + 10) = 0;
        *H(m + 8) = 0;
        *H(m + 6) = 0;
        *H(m + 4) = 0;
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D440(Cpu *c);
void f_0886DC78(Cpu *c);
void f_088823E0(Cpu *c);
void f_08999310(Cpu *c);

/* A jump attack's step table: the return points and the pushes of one fighter's routine. */
struct jump_attack {
    uint32_t ra_d440, ra_370d8, ra_act_gnd, ra_act_air;
    uint32_t dxg, dyg, ra_push_g, dxa, dya, ra_push_a;
    void (*after)(Cpu *);
    uint32_t ra_after, ra_run1, ra_run2, ra_land;
    int clear696;
};

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails557(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails557(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails557(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): step 0 starts (step 1, 0x0886D440, 0x088370D8, action 0x2B or 0x2F in the air +73); step 1
 * waits for a +76 hit to step on (+237 -1, +82 0x1E, the 0x088823E0 push by the air state, then
 * `after`), with 0x08861848; step 2 the +82 timer, at 0 the landing (+73) and 0x0886DC78, else
 * 0x08861848. */
static void jump_attack_run(Cpu *c, const struct jump_attack *j) {
    uint32_t x = frame_x_in_tails557(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        *B(x + 7) = 1;
        if (j->clear696) *B(x + 696) = 0;
        call_x_tails557(c, x, f_0886D440, j->ra_d440);
        call_x_tails557(c, x, f_088370D8, j->ra_370d8);
        if (S8(x + 73) != 0) { c->r[5] = 0x2F; call_x_tails557(c, x, f_0886163C, j->ra_act_air); }
        else { c->r[5] = 0x2B; call_x_tails557(c, x, f_0886163C, j->ra_act_gnd); }
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 76);
        if (c->r[5] != 0) {
            *B(x + 7) = 2;
            *B(x + 237) = 0xFF;
            *H(x + 82) = 0x1E;
            if (S8(x + 73) != 0) { c->r[5] = j->dxa; c->r[6] = j->dya; call_x_tails557(c, x, f_088823E0, j->ra_push_a); }
            else { c->r[5] = j->dxg; c->r[6] = j->dyg; call_x_tails557(c, x, f_088823E0, j->ra_push_g); }
            call_x_tails557(c, x, j->after, j->ra_after);
        }
        call_x_tails557(c, x, f_08861848, j->ra_run1);
    } else if (s == 2) {
        int32_t t = S16(x + 82) - 1;
        c->r[5] = (uint32_t)t << 16;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t != 0) call_x_tails557(c, x, f_08861848, j->ra_run2);
        else {
            if (S8(x + 73) != 0) {
                *B(x + 4) = 1;
                c->r[5] = 3;
                *B(x + 5) = 0;
                *B(x + 6) = 3;
                *B(x + 7) = 1;
            }
            call_x_tails557(c, x, f_0886DC78, j->ra_land);
        }
    }
    frame_x_out_tails557(c);
}

SFA_FUNC(08994C70, jump_attack_steps_g) {
    static const struct jump_attack j = {
        0x08994CA0u, 0x08994CA8u, 0x08994CC0u, 0x08994CD0u,
        1, 0x49, 0x08994D18u, 0xFFFFFFFBu, 0x44, 0x08994D30u,
        f_08999310, 0x08994D38u, 0x08994D40u, 0x08994D74u, 0x08994DA0u, 1,
    };
    jump_attack_run(c, &j);
}



void f_0880B6CC(Cpu *c);
void f_088331E4(Cpu *c);
void f_08833220(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D465C(Cpu *c);
void f_088D48E8(Cpu *c);
void f_088D4A38(Cpu *c);
void f_088D4AE4(Cpu *c);
void f_088D5310(Cpu *c);

/* (s, arg): an options screen with five entries in 0x09525DA0. On the list page (+6 0) the
 * input object (0x09525DF0) confirms (0x088331E4: the page opens, sound 0x39) or backs out
 * (0x08833220: entry 4, sound 0x2F), and its directions (+12) move the cursor +8 around the
 * entries' layout (sound 0x38); on an entry's page its handler runs (0x088D465C, 0x088D5310,
 * 0x088D48E8, 0x088D4A38, 0x088D4AE4). Then the help line +40 takes the 0x08A3E810 text of the
 * +45 / +46 item when its 0x08A3E850 bit is set in +16 (else -1), and 0x08837690, 0x08887AFC,
 * 0x0880B6CC draw. The compare register (at) keeps the last entry tested. A 0x20 frame keeping
 * s0..s2. */
SFA_FUNC(088D4F60, options_five_entries) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    uint32_t s = ARG(0), arg = c->r[5];
    c->r[6] = *H(s + 6);
    const uint32_t O = 0x09525DA0u, input = 0x09525DF0u;
    c->r[16] = O;
    *W(sp + 20) = c->r[17];
    c->r[17] = s;
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[31];
    ARG(0) = arg;
    uint32_t cur;
    if (c->r[6] == 0) {
        c->r[18] = 0x09520000u;
        ARG(0) = *W(input); c->r[5] = 0;
        f_088331E4(c);
        if (c->r[2] != 0) {
            c->r[5] = (uint32_t)*H(s + 6) + 1;
            *H(s + 6) = (uint16_t)c->r[5];
            ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
            f_0887C4CC(c);
            goto help;
        }
        ARG(0) = *W(input);
        f_08833220(c);
        ARG(0) = 4;
        if (c->r[2] != 0) {
            *H(s + 8) = 4;
            ARG(0) = 0; c->r[5] = 0x2F; c->r[6] = 0xC0;
            f_0887C4CC(c);
            goto help;
        }
        cur = *H(s + 8);
        c->r[5] = cur;
        ARG(0) = cur < 5;
        if (ARG(0) == 0) goto help;
        uint32_t dirs = *W(*W(input) + 12);
        c->r[18] = dirs;
        c->r[1] = cur + 1 < 4 ? cur + 1 : 4;
        if (cur == 0) c->r[1] = 4;
        /* The entries' layout: for each entry the moves by direction bit (1, 2, 4, 8 tried in
         * the order listed), -1 none. */
        static const struct { uint32_t bit[3]; int32_t to[3]; uint32_t ra[3]; uint32_t none; } nav[5] = {
            { { 1, 0, 0 }, { 1, -1, -1 }, { 0x088D5050u, 0, 0 }, 1 },
            { { 2, 4, 0 }, { 0, 2, -1 }, { 0x088D5078u, 0x088D50A0u, 0 }, 2 },
            { { 2, 4, 8 }, { 0, 3, 1 }, { 0x088D50C8u, 0x088D50F4u, 0x088D511Cu }, 1 },
            { { 2, 1, 8 }, { 0, 4, 2 }, { 0x088D5144u, 0x088D5170u, 0x088D5198u }, 2 },
            { { 2, 8, 0 }, { 3, 2, -1 }, { 0x088D51C4u, 0x088D51ECu, 0 }, 2 },
        };
        int moved = 0;
        for (int k = 0; k < 3 && nav[cur].to[k] >= 0; k++) {
            ARG(0) = dirs & nav[cur].bit[k];
            if (ARG(0) != 0) {
                *H(s + 8) = (uint16_t)nav[cur].to[k];
                ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
                c->r[31] = nav[cur].ra[k]; f_0887C4CC(c);
                moved = 1;
                break;
            }
        }
        if (!moved) ARG(0) = nav[cur].none;
        goto help;
    }
    cur = *H(s + 8);
    c->r[5] = cur;
    c->r[6] = cur < 5;
    if (c->r[6] == 0) goto help;
    c->r[1] = cur == 0 ? 4 : cur + 1 < 4 ? cur + 1 : 4;
    {
        static void (*const page[5])(Cpu *) = { f_088D465C, f_088D5310, f_088D48E8, f_088D4A38, f_088D4AE4 };
        static const uint32_t ra[5] = { 0x088D5234u, 0x088D5248u, 0x088D525Cu, 0x088D5270u, 0x088D5284u };
        ARG(0) = s; c->r[5] = arg;
        c->r[31] = ra[cur]; page[cur](c);
    }
help:
    {
        int32_t item = S8(O + 45) * 3 + S8(O + 46);
        ARG(0) = (uint32_t)item;
        c->r[6] = *W(O + 16);
        c->r[7] = 1;
        c->r[5] = c->r[6] & (1u << (*B(0x08A3E850u + (uint32_t)item) & 31));
        if (c->r[5] != 0) {
            c->r[5] = 0x08A3E810u;
            ARG(0) = (uint32_t)S16(0x08A3E810u + ((uint32_t)item << 1));
            *H(O + 40) = (uint16_t)ARG(0);
        } else {
            c->r[5] = 0x08A40000u;
            ARG(0) = 0xFFFFFFFFu;
            *H(O + 40) = 0xFFFF;
        }
    }
    f_08837690(c);
    f_08887AFC(c);
    f_0880B6CC(c);
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}


#define P1     0x092E3EA0u
#define P2     0x092E4338u

void f_08823338(Cpu *c);
void f_0887DFB8(Cpu *c);

/* (spark): started: +4 steps on, +86 = 5, +24 = 7, +72 = 1, +14 from its owner (+88), the hit voice
   (0x0887DFB8); with +82 and neither fighter's +320, effect 4 / 3 (0x08823338) is tied to it (+124);
   +38 / +12 / +13 cleared and its kind's (+3) first step run (0x08A24284 table). */
SFA_FUNC(0887D57C, spark_start) {
    gaddr o = ARG(0);
    uint32_t ra = c->r[31], s0 = c->r[16];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0;
    c->r[16] = o;
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *H(o + 86) = 5; *H(o + 24) = 7;
    gaddr ow = *W(o + 88);
    *B(o + 72) = 1;
    *B(o + 14) = *B(ow + 14);
    *W(c->r[29] + 20) = ra;
    ARG(0) = o; ARG(1) = ow; f_0887DFB8(c);
    if (S16(o + 82) != 0 && (S8(P1 + 320) | S8(P2 + 320)) == 0) {
        ARG(0) = 4; ARG(1) = 3; f_08823338(c);
        *W(c->r[2] + 124) = o;
    }
    uint32_t kind = *B(o + 3);
    *H(o + 38) = 0; *B(o + 12) = 0; *B(o + 13) = 0;
    ARG(0) = o; c->r[31] = 0x0887D62Cu;
    rt_call_indirect(c, *W(0x08A24284u + (kind << 2)));
    c->r[16] = s0; c->r[31] = ra;
    c->r[29] += 0x20;
}


#define GAME    0x08E75910u
#define BATTLE  0x092E1228u

void f_0882196C(Cpu *c);
void f_08855D80(Cpu *c);

static void set_anim(Cpu *c, gaddr o, uint32_t anim) { c->r[4] = o; c->r[5] = anim; f_0882196C(c); }

/* (object): placed by the intro (layer 5, -0x90, 0x78), +4 on, kind 6; +73 by the fight's state (BATTLE +
   16, + 5, + 32 and GAME + 137: 2 - 5), the matching run of 0x08A16F34 copied into 0x08A16750's entries up
   to the first value not above 0; animation 0x08A16B18. */
SFA_FUNC(08856B38, intro_setup_73) {
    gaddr o = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    c->r[5] = 5; c->r[6] = 0xFFFFFF70u; c->r[7] = 0x78;
    f_08855D80(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 148) = 1;
    *H(o + 86) = 6;
    *W(o + 164) = 1;
    uint32_t mode, k;
    if (S8(BATTLE + 16) != 0) { mode = 2; k = 0; }
    else if (S8(BATTLE + 5) == 0) { mode = 3; k = 2; }
    else if (S8(BATTLE + 32) != 0 && S8(GAME + 137) == 0) { mode = 5; k = 5; }
    else { mode = 4; k = 6; }
    *B(o + 73) = (uint8_t)mode;
    gaddr to = 0x08A16750u;
    int16_t v;
    do {
        v = S16(0x08A16F34u + k * 2);
        k = (k + 1) & 0xFFFF;
        *H(to + 4) = (uint16_t)v;
        to += 6;
    } while (v > 0);
    set_anim(c, o, *W(0x08A16B0Cu + 12));
    c->r[29] += 0x20;
    c->r[16] = s16;
}



void f_08823970(Cpu *c);
void f_088392E4(Cpu *c);
void f_0887A10C(Cpu *c);
void f_088A2808(Cpu *c);
void f_088B098C(Cpu *c);
void f_088B09B0(Cpu *c);

/* (a, b): the fight started (0x08823970), and the two 0x354 records at 0x09358528 and 0x0935887C
   cleared and given to the two sides (0x092E3EA0 / 0x092E4338 +784). */
SFA_FUNC(088D42F0, fight_start_two_records) {
    gaddr s16 = c->r[16], s17 = c->r[17];
    c->r[29] -= 0x20;
    f_08823970(c);
    c->r[16] = 0x09358410u;
    c->r[17] = 0x09358528u;
    c->r[4] = c->r[17]; f_088392E4(c);
    c->r[16] = 0x0935887Cu;
    c->r[4] = c->r[16]; f_088392E4(c);
    *W(0x092E3EA0u + 784) = 0x09358528u;
    *W(0x092E4338u + 784) = 0x0935887Cu;
    c->r[4] = 0x092E4338u;
    c->r[29] += 0x20;
    c->r[16] = s16; c->r[17] = s17;
}

/* (object): once GAME +10 has 0x200, +5 moves on, +96 / +100 from +74 / +28, and the swap 0x088B098C. */
SFA_FUNC(088B08F8, on_200_swap) {
    gaddr o = ARG(0), s16 = c->r[16];
    c->r[29] -= 0x20;
    c->r[16] = o;
    if (*H(GAME + 10) & 0x200) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        int32_t v = S8(o + 74);
        *W(o + 96) = (uint32_t)v;
        *W(o + 100) = *W(o + 28);
        c->r[4] = o; c->r[5] = (uint32_t)v; f_088B09B0(c);
        c->r[4] = o; f_088B098C(c);
    }
    c->r[29] += 0x20;
    c->r[16] = s16;
}

/* (me, a, list): with +424 bit 0x20 +4 moves on and state 1's step (0x088A2808); otherwise +5 moves on,
   the list's first byte is cleared and +82 = 600. */
SFA_FUNC(088A2660, bselect_on_20) {
    gaddr me = ARG(0), q = ARG(2);
    c->r[29] -= 0x20;
    if (S16(me + 424) & 0x20) {
        *B(me + 4) = (uint8_t)(*B(me + 4) + 1);
        c->r[4] = me; c->r[6] = q; c->r[7] = q;
        f_088A2808(c);
    } else {
        *B(me + 5) = (uint8_t)(*B(me + 5) + 1);
        *B(q) = 0;
        *H(me + 82) = 0x258;
        c->r[4] = q;
    }
    c->r[29] += 0x20;
}

/* (object): +4 moves on and it is set up as picture 8 + its +3 (+84 is 0 for +3 = 3, otherwise 1). */
SFA_FUNC(088BC7FC, setup_picture_by_3) {
    gaddr o = ARG(0);
    uint32_t k = *B(o + 3);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + 9) = 3;
    *B(o + 14) = 0;
    *H(o + 24) = 7;
    *B(o + 12) = 1;
    *B(o + 13) = (uint8_t)(k + 8);
    *B(o + 11) = 0;
    *H(o + 82) = 0;
    *H(o + 86) = 0x16;
    *W(o + 164) = 1;
    *H(o + 84) = k == 3 ? 0 : 1;
    *W(o + 148) = 3;
}

/* (fighter, script): script command: +490 from the script; at or past the level (+508) read on,
   otherwise the fighter's script ends (state 1, step 2). */
SFA_FUNC(08877FBC, fighter_script_cmd_490) {
    gaddr f = ARG(0), p = ARG(1);
    int32_t v = S16(p);
    *H(f + 490) = (uint16_t)v;
    int32_t d = (int16_t)(v - S16(f + 508));
    c->r[2] = p + 2;
    c->r[29] -= 0x20;
    if (d >= 0) {
        c->r[5] = p + 2; c->r[6] = (uint32_t)d; c->r[7] = (uint32_t)(v - S16(f + 508));
        f_0887A10C(c);
    } else {
        *B(f + 482) = 1; *B(f + 483) = 0;
        *B(f + 4) = 1; *B(f + 6) = 2; *B(f + 7) = 0; *B(f + 5) = 0;
        *B(f + 78) = 0; *B(f + 497) = 0;
        c->r[5] = 1; c->r[6] = 2;
    }
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_08861848(Cpu *c);

static void bump(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): ticked; without a frame flag +7 steps on, and facing left (+11 clear) the x speeds turn. */
SFA_FUNC(08996A84, move_tick_turn_speed) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    call1(c, o, f_08861848, 0x08996A98u);
    if (S8(o + 77) == 0) {
        bump(o + 7);
        if (*B(o + 11) == 0) { *W(o + 96) = 0u - *W(o + 96); *W(o + 104) = 0u - *W(o + 104); }
    }
    leave(c, sv);
}

/* (fighter): ticked; without a frame flag +7 steps on, +73 = 1, +78 = -1 and the mark (+0x334) takes
   0x08821330's +16. */
SFA_FUNC(08906E74, move_tick_mark) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    call1(c, o, f_08861848, 0x08906E88u);
    if (S8(o + 77) == 0) {
        bump(o + 7); *B(o + 73) = 1; *B(o + 78) = 0xFF;
        call1(c, o, f_08821330, 0x08906EB8u);
        *W(o + 0x334) = *W(c->r[2] + 16);
    }
    leave(c, sv);
}



void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);

static void bump_moves155(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves155(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves155(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): +7 steps on, +82 = 60, facing +697; in battle setting 3 (+56) its +692 of 2 / 3 moves to 4 /
   5; move 0. */
SFA_FUNC(08961188, move_intro_wait) {
    gaddr o = ARG(0);
    uint32_t ra;
    bump_moves155(o + 7);
    *B(o + 0x52) = 0x3C;
    *B(o + 11) = *B(o + 697);
    int32_t setting = S16(BATTLE + 56);
    frame_in(c, &ra);
    if (setting == 3) {
        int32_t m = S8(o + 692);
        if (m == 2 || m == 3) *B(o + 692) = (uint8_t)(m + 2);
    }
    call2(c, o, 0, f_0886163C, 0x089611F0u);
    frame_out_moves155(c, ra);
}

/* (fighter): flies (+16 by +96, +20 by +100 by +108); once falling +7 steps on, +820 = its +194 and move
   9 + its +194; else ticked. */
SFA_FUNC(088EFA64, move_fly_then_9) {
    gaddr o = ARG(0);
    uint32_t ra;
    *W(o + 16) = *W(o + 16) + *W(o + 96);
    uint32_t vy = *W(o + 100);
    *W(o + 20) = *W(o + 20) + vy;
    uint32_t v = vy + *W(o + 108);
    frame_in(c, &ra);
    *W(o + 100) = v;
    if ((int32_t)v < 0) {
        int32_t k = S8(o + 194);
        bump_moves155(o + 7);
        *W(o + 820) = (uint32_t)k;
        call2(c, o, (uint32_t)(k + 9) & 0xFFFF, f_088616EC, 0x088EFAD0u);
    } else call1_moves155(c, o, f_08861848, 0x088EFAA4u);
    frame_out_moves155(c, ra);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves217(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves217(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves217(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves217(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static uint32_t by_str(gaddr o, uint32_t base) { return (uint32_t)(S8(o + 194) + (int32_t)base) & 0xFFFF; }

/* (fighter): +262 = 1, step 1, the meter by 4, 0x08837098 and move `base` + strength. */
static void special_step1(Cpu *c, uint32_t base, uint32_t b0, uint32_t b1, uint32_t b2) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves217(c, o, sv);
    *B(o + 262) = 1; *B(o + 7) = 1;
    call2_moves217(c, o, 4, f_0886CA2C, b0);
    call1_moves217(c, o, f_08837098, b1);
    call2_moves217(c, o, by_str(o, base), f_088616EC, b2);
    leave_moves217(c, sv);
}

SFA_FUNC(088F837C, special_step1_15) { special_step1(c, 0x15, 0x088F83A4u, 0x088F83ACu, 0x088F83C0u); }


void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves221(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves221(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void step_on(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* (fighter): +7 on, +262 = 1, the meter by strength + 3, 0x08837098 and move 0x10 (stance 1) or 0x11 +
   strength. */
static void special_stance(Cpu *c, const uint32_t b[3]) {
    gaddr o = ARG(0);
    uint32_t ra = c->r[31], s0 = c->r[16], s1 = c->r[17];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; c->r[16] = o;
    step_on(o);
    int32_t s = S8(o + 194);
    *W(c->r[29] + 20) = s1; c->r[17] = 1;
    *B(o + 262) = 1;
    *W(c->r[29] + 24) = ra;
    call2_moves221(c, o, (uint32_t)(s + 3), f_0886CA2C, b[0]);
    call1_moves221(c, o, f_08837098, b[1]);
    uint32_t base = S8(o + 236) == 1 ? 0x10 : 0x11;
    call2_moves221(c, o, (base + (uint32_t)S8(o + 194)) & 0xFFFF, f_088616EC, b[2]);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra;
    c->r[29] += 0x20;
}

SFA_FUNC(088EF84C, special_stance_a) {
    static const uint32_t b[3] = { 0x088EF884u, 0x088EF88Cu, 0x088EF8B4u };
    special_stance(c, b);
}


void f_08821330(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves225(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves225(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves225(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves225(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void enter3(Cpu *c, gaddr o, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = o;
}

static void leave3(Cpu *c, const uint32_t sv[3]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20;
}

static void step_on_moves225(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

static void speeds4(gaddr o, gaddr e) {
    *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4); *W(o + 100) = *W(e + 8); *W(o + 108) = *W(e + 12);
}

/* (fighter): +7 on, +262 = 1, the meter by 2, 0x08837098, a leap at 0x08821330's object (x 1/32 of the
   distance to it, 384 past it facing left), y 9.0 / -0.375 and move 5 + 2 x strength. */
SFA_FUNC(08906DD8, special_leap_at_object) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves225(c, o, sv);
    step_on_moves225(o); *B(o + 262) = 1;
    call2_moves225(c, o, 2, f_0886CA2C, 0x08906E08u);
    call1_moves225(c, o, f_08837098, 0x08906E10u);
    call1_moves225(c, o, f_08821330, 0x08906E18u);
    uint32_t t = *W(c->r[2] + 16);
    if (*B(o + 11) == 0) t += 0x1800000u;
    uint32_t x = *W(o + 16);
    *W(o + 104) = 0;
    *W(o + 96) = (uint32_t)((int32_t)(t - x) >> 5);
    int32_t s = S8(o + 194);
    *W(o + 100) = 0x90000; *W(o + 108) = 0xFFFFA000u;
    call2_moves225(c, o, (uint32_t)((s << 1) + 5), f_088616EC, 0x08906E64u);
    leave_moves225(c, sv);
}

/* (fighter): +7 on, +73 / +262 = 1, +123 cleared, the four speeds by strength (0x08A98938), the meter by
   6, 0x08837098 and move 0x29 + strength. */
SFA_FUNC(089969E8, special_air_29) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves225(c, o, sv);
    uint32_t st = *B(o + 7);
    int32_t s = S8(o + 194);
    *B(o + 7) = (uint8_t)(st + 1);
    *B(o + 73) = 1; *B(o + 262) = 1; *B(o + 123) = 0;
    speeds4(o, 0x08A98938u + ((uint32_t)s << 4));
    call2_moves225(c, o, 6, f_0886CA2C, 0x08996A58u);
    call1_moves225(c, o, f_08837098, 0x08996A60u);
    call2_moves225(c, o, (uint32_t)(S8(o + 194) + 0x29) & 0xFFFF, f_088616EC, 0x08996A74u);
    leave_moves225(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by strength + 5, 0x08837098, +20 cleared, a jump (y 4.0 /
   -0.375, +73 = 1, x by strength from 0x08A43AE8 toward the facing) and move 7. */
SFA_FUNC(088EF9BC, special_jump_7_b) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3(c, o, sv);
    step_on_moves225(o);
    int32_t s = S8(o + 194);
    c->r[17] = 1;
    *B(o + 262) = 1;
    call2_moves225(c, o, (uint32_t)(s + 5), f_0886CA2C, 0x088EF9F4u);
    call1_moves225(c, o, f_08837098, 0x088EF9FCu);
    *H(o + 20) = 0; *W(o + 100) = 0x40000;
    int32_t s2 = S8(o + 194);
    *B(o + 73) = 1; *W(o + 108) = 0xFFFFA000u;
    uint32_t v = *W(0x08A43AE8u + ((uint32_t)s2 << 2));
    *W(o + 96) = *B(o + 11) != 0 ? v : 0u - v;
    call2_moves225(c, o, 7, f_088616EC, 0x088EFA50u);
    leave3(c, sv);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0892B188(Cpu *c);

static void call1_moves226(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves226(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves226(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves226(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): step 1, 0x0892B188, +262 = 1, the meter by 9, 0x08837098, a pending +828 (cleared) sets
   +573 = -1 and +656 = 7, a jump by strength (x 1.5 + 2 per level, y 2.5 + 2 per level, brake -0.5,
   fall -0.375) and move 4 + strength. */
SFA_FUNC(0892AF54, special_jump_4) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves226(c, o, sv);
    *B(o + 7) = 1;
    call1_moves226(c, o, f_0892B188, 0x0892AF74u);
    *B(o + 262) = 1;
    call2_moves226(c, o, 9, f_0886CA2C, 0x0892AF88u);
    call1_moves226(c, o, f_08837098, 0x0892AF90u);
    if (*W(o + 828) != 0) { *W(o + 828) = 0; *B(o + 573) = 0xFF; *B(o + 656) = 7; }
    int32_t s = S8(o + 194);
    uint32_t k = (uint32_t)s << 17;
    *W(o + 96) = k + 0x30000; *W(o + 100) = k + 0x50000;
    *W(o + 104) = 0xFFFF8000u; *W(o + 108) = 0xFFFFA000u;
    call2_moves226(c, o, (uint32_t)(s + 4) & 0xFFFF, f_088616EC, 0x0892AFF0u);
    leave_moves226(c, sv);
}



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);

static void call1_moves232(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves232(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves232(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves232(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void step_on_moves232(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* the meter by distance, 0x088370D8 and 0x0887D144 */
static void gain(Cpu *c, gaddr o, uint32_t b) { call1_moves232(c, o, f_0886D468, b); }

static void a70(Cpu *c, gaddr o, uint32_t b) { call1_moves232(c, o, f_088370D8, b); }

static void k144(Cpu *c, gaddr o, uint32_t b) { call1_moves232(c, o, f_0887D144, b); }

static void move(Cpu *c, gaddr o, uint32_t n, uint32_t b) { call2_moves232(c, o, n, f_088616EC, b); }

/* strength + base, kept to 16 bits when `mask` */
static uint32_t by_s(gaddr o, int32_t base, int mask) {
    uint32_t n = (uint32_t)(S8(o + 194) + base);
    return mask ? n & 0xFFFF : n;
}

/* +7 on, 0x0887D144, the gain, 0x088370D8 and move strength + `base` (16 bits). */
static void k_gain_by_s(Cpu *c, int32_t base, const uint32_t b[4]) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    step_on_moves232(o);
    k144(c, o, b[0]); gain(c, o, b[1]); a70(c, o, b[2]);
    move(c, o, by_s(o, base, 1), b[3]);
    leave_moves232(c, sv);
}

SFA_FUNC(088EFFBC, start_k_gain_27) {
    static const uint32_t b[4] = { 0x088EFFDCu, 0x088EFFE4u, 0x088EFFECu, 0x088F0000u }; k_gain_by_s(c, 0x27, b);
}


void f_08821424(Cpu *c);

static void frame_s0_out_shapes442(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the routine for its step (+o) from the table, then g (obj) while its +o2 is below lim. */
static void steps_then_if_below(Cpu *c, int o, uint32_t table, uint32_t b1, int o2, int lim, GuestFn g, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = table;
    ARG(0) = ((uint32_t)*B(c->r[16] + o) << 2) + table;
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = (int32_t)*B(c->r[16] + o2) < lim;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = b2; g(c); }
    frame_s0_out_shapes442(c);
}

/* step_table_then_if_below */
SFA_FUNC(088C03E8, steps_088C03E8) { steps_then_if_below(c, 4, 0x08A3B4F4u, 0x088C0418u, 4, 2, f_08821424, 0x088C0430u); }

SFA_FUNC(088C05D4, steps_088C05D4) { steps_then_if_below(c, 4, 0x08A3B504u, 0x088C0604u, 4, 2, f_08821424, 0x088C061Cu); }

SFA_FUNC(088C075C, steps_088C075C) { steps_then_if_below(c, 4, 0x08A3B514u, 0x088C078Cu, 4, 2, f_08821424, 0x088C07A4u); }

SFA_FUNC(088C0A00, steps_088C0A00) { steps_then_if_below(c, 4, 0x08A3B524u, 0x088C0A30u, 4, 2, f_08821424, 0x088C0A48u); }

SFA_FUNC(088C17FC, steps_088C17FC) { steps_then_if_below(c, 4, 0x08A3B8E8u, 0x088C182Cu, 4, 2, f_08821424, 0x088C1844u); }

SFA_FUNC(088C19E8, steps_088C19E8) { steps_then_if_below(c, 4, 0x08A3B8F8u, 0x088C1A18u, 4, 2, f_08821424, 0x088C1A30u); }

SFA_FUNC(088C1B78, steps_088C1B78) { steps_then_if_below(c, 4, 0x08A3B908u, 0x088C1BA8u, 4, 2, f_08821424, 0x088C1BC0u); }

SFA_FUNC(088C1CF0, steps_088C1CF0) { steps_then_if_below(c, 4, 0x08A3B918u, 0x088C1D20u, 4, 2, f_08821424, 0x088C1D38u); }

SFA_FUNC(088C3894, steps_088C3894) { steps_then_if_below(c, 4, 0x08A3C54Cu, 0x088C38C4u, 4, 2, f_08821424, 0x088C38DCu); }

SFA_FUNC(088C3A1C, steps_088C3A1C) { steps_then_if_below(c, 4, 0x08A3C55Cu, 0x088C3A4Cu, 4, 2, f_08821424, 0x088C3A64u); }

SFA_FUNC(088C3C2C, steps_088C3C2C) { steps_then_if_below(c, 4, 0x08A3C56Cu, 0x088C3C5Cu, 4, 2, f_08821424, 0x088C3C74u); }



void f_088219B0(Cpu *c);

/* (object): +4 moves on; set up as kind 0x1B with +148 = 13; facing (+11) = +3. */
SFA_FUNC(088B0BCC, setup_1b) {
    gaddr o = ARG(0);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 148) = 13;
    *H(o + 86) = 0x1B;
    *W(o + 164) = 0;
    *B(o + 12) = 1;
    *H(o + 16) = 0; *H(o + 38) = 0;
    *B(o + 15) = 0; *B(o + 9) = 0; *B(o + 13) = 0;
    *H(o + 24) = 3;
    *B(o + 11) = *B(o + 3);
}

/* (object): x (+18) moves by +98; while it is past the limit +76:+77 (a big-endian u16), it is taken
   back by that much. Then animated. */
SFA_FUNC(088BCAFC, move_98_wrap_right) {
    gaddr o = ARG(0);
    int16_t step = S16(o + 98);
    uint32_t sum = (uint32_t)((int32_t)S16(o + 18) + step);
    *H(o + 18) = (uint16_t)sum;
    c->r[29] -= 0x20;
    *B(c->r[29] + 17) = *B(o + 76);
    *B(c->r[29] + 16) = *B(o + 77);
    uint32_t lim = *H(c->r[29] + 16);
    int32_t x = S16(o + 18);
    int less = (int32_t)lim < x;
    if (less) *H(o + 18) = (uint16_t)((uint32_t)x - lim);
    c->r[5] = (uint32_t)x - lim; c->r[6] = (uint32_t)x; c->r[7] = (uint32_t)less;
    f_088219B0(c);
    c->r[29] += 0x20;
}

/* (object, other): +1 = whether the other's +1 is set; types 5 - 9 (+3) also take the other's place. */
SFA_FUNC(088B1E18, follow_shown_and_place) {
    gaddr o = ARG(0), w = ARG(1);
    uint32_t type = *B(o + 3);
    *B(o + 1) = *B(w + 1) != 0 ? 1 : 0;
    if (type >= 5 && type <= 9) {
        *H(o + 18) = (uint16_t)S16(w + 18);
        *H(o + 22) = (uint16_t)S16(w + 22);
    }
}



SFA_FUNC(0888A398, step_0888A398) { run_step(c, *B(ARG(0) + 128), 0x08A26AF4u, 5, 0x0888A3C0u); }

SFA_FUNC(0888A70C, step_0888A70C) { run_step(c, *B(ARG(0) + 128), 0x08A26B04u, 5, 0x0888A734u); }

SFA_FUNC(0889D914, step_0889D914) { run_step(c, *B(ARG(0) + 4), 0x08A2ACC0u, 5, 0x0889D93Cu); }

SFA_FUNC(0889FD90, step_0889FD90) { run_step(c, *B(ARG(0) + 4), 0x08A2B30Cu, 6, 0x0889FDB8u); }

SFA_FUNC(088A8A24, step_088A8A24) { run_step(c, *B(ARG(0) + 4), 0x08A2BE94u, 5, 0x088A8A4Cu); }

SFA_FUNC(088A8B2C, step_088A8B2C) { run_step(c, *B(ARG(0) + 4), 0x08A2BEA4u, 5, 0x088A8B54u); }

SFA_FUNC(088A8C18, step_088A8C18) { run_step(c, *B(ARG(0) + 4), 0x08A2BEB4u, 5, 0x088A8C40u); }

SFA_FUNC(088B02BC, step_088B02BC) { run_step(c, *B(ARG(0) + 4), 0x08A2F24Cu, 5, 0x088B02E4u); }

SFA_FUNC(088B04A8, step_088B04A8) { run_step(c, *B(ARG(0) + 4), 0x08A2F274u, 5, 0x088B04D0u); }

SFA_FUNC(088B0684, step_088B0684) { run_step(c, *B(ARG(0) + 4), 0x08A2F29Cu, 5, 0x088B06ACu); }

SFA_FUNC(088B073C, step_088B073C) { run_step(c, *B(ARG(0) + 5), 0x08A2F2ACu, 5, 0x088B0764u); }

SFA_FUNC(088BFB30, step_088BFB30) { run_step(c, *B(ARG(0) + 128), 0x08A3B160u, 5, 0x088BFB58u); }

SFA_FUNC(088BFF2C, step_088BFF2C) { run_step(c, *B(ARG(0) + 3), 0x08A3B484u, 5, 0x088BFF54u); }

SFA_FUNC(088BFF60, step_088BFF60) { run_step(c, *B(ARG(0) + 4), 0x08A3B4E0u, 5, 0x088BFF88u); }

SFA_FUNC(088C1370, step_088C1370) { run_step(c, *B(ARG(0) + 3), 0x08A3B878u, 5, 0x088C1398u); }

SFA_FUNC(088C13A4, step_088C13A4) { run_step(c, *B(ARG(0) + 4), 0x08A3B8D4u, 5, 0x088C13CCu); }

SFA_FUNC(088C3134, step_088C3134) { run_step(c, *B(ARG(0) + 3), 0x08A3C4ACu, 5, 0x088C315Cu); }

SFA_FUNC(088C3168, step_088C3168) { run_step(c, *B(ARG(0) + 4), 0x08A3C528u, 5, 0x088C3190u); }

SFA_FUNC(088C3E34, step_088C3E34) { run_step(c, *B(ARG(0) + 4), 0x08A3C57Cu, 5, 0x088C3E5Cu); }

SFA_FUNC(088CCC38, step_088CCC38) { run_step(c, (uint32_t)S8(ARG(0) + 1), 0x08A3C698u, 5, 0x088CCC60u); }

SFA_FUNC(088D4388, step_088D4388) { run_step(c, *H(ARG(0) + 4), 0x08A3E8ACu, 6, 0x088D43B0u); }

SFA_FUNC(088EB648, step_088EB648) { run_step(c, *B(ARG(0) + 128), 0x08A3F5E0u, 5, 0x088EB670u); }

SFA_FUNC(0895CEF4, step_0895CEF4) { run_step(c, *B(ARG(0) + 7), 0x08A859ECu, 5, 0x0895CF1Cu); }

SFA_FUNC(089A3844, step_089A3844) { run_step(c, *B(ARG(0) + 7), 0x08A9D544u, 5, 0x089A386Cu); }



/* ---------------------------------------------------------------- counters */
static void inc8(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

/* (object): +20 or +16 (16.16 places) moved by -0.5, or +20 by +1.5. */
static void add32(gaddr a, uint32_t v) { *W(a) += v; }

SFA_FUNC(088EF404, answer_1_088EF404) { RETURN(1); }

SFA_FUNC(088F7E6C, answer_1_088F7E6C) { RETURN(1); }

SFA_FUNC(08906868, answer_1_08906868) { RETURN(1); }

SFA_FUNC(08909FD8, answer_1_08909FD8) { RETURN(1); }

SFA_FUNC(089104F8, answer_1_089104F8) { RETURN(1); }

SFA_FUNC(0892AE6C, answer_1_0892AE6C) { RETURN(1); }

SFA_FUNC(0895CD7C, answer_1_0895CD7C) { RETURN(1); }

SFA_FUNC(08994ACC, answer_1_08994ACC) { RETURN(1); }

SFA_FUNC(089A3790, answer_1_089A3790) { RETURN(1); }

/* (object): +5 counted on. */
SFA_FUNC(088ADE8C, step_on_5_a) { inc8(ARG(0) + 5); }

/* (object): +9 counted on. */
SFA_FUNC(088A9A10, count_9_a) { inc8(ARG(0) + 9); }

SFA_FUNC(088A9AB0, count_9_b) { inc8(ARG(0) + 9); }

SFA_FUNC(088A9BE0, count_9_c) { inc8(ARG(0) + 9); }

SFA_FUNC(088A9FC4, count_9_e) { inc8(ARG(0) + 9); }

SFA_FUNC(088AA49C, count_9_f) { inc8(ARG(0) + 9); }

SFA_FUNC(088AAACC, count_9_g) { inc8(ARG(0) + 9); }

SFA_FUNC(088AAEC8, count_9_h) { inc8(ARG(0) + 9); }

SFA_FUNC(088AB28C, count_9_i) { inc8(ARG(0) + 9); }

SFA_FUNC(088AB420, count_9_j) { inc8(ARG(0) + 9); }

SFA_FUNC(088ABE88, count_9_k) { inc8(ARG(0) + 9); }

SFA_FUNC(088AC008, count_9_l) { inc8(ARG(0) + 9); }

SFA_FUNC(088AC090, count_9_m) { inc8(ARG(0) + 9); }

/* (object): +17 counted on. */
SFA_FUNC(088AB4A8, count_17_a) { inc8(ARG(0) + 17); }

SFA_FUNC(088AB804, count_17_c) { inc8(ARG(0) + 17); }

/* (record): +32 / +36 / +40 counted on. */
SFA_FUNC(089DE684, count_32) { inc8(ARG(0) + 32); }

SFA_FUNC(089DE6F0, count_36) { inc8(ARG(0) + 36); }

SFA_FUNC(089DE788, count_40) { inc8(ARG(0) + 40); }

SFA_FUNC(088AD460, up_half_20_a) { add32(ARG(0) + 20, 0xFFFF8000u); }

/* The word at 0x08B027E4 counted down by 2. */
SFA_FUNC(088A9AC0, count_down_08B027E4) { add32(0x08B027E4u, 0xFFFFFFFEu); }

SFA_FUNC(088AC0D4, count_9_clear_13) { gaddr o = ARG(0); *B(o + 13) = 0; inc8(o + 9); }

/* (fighter): +194 = 1, and 1 back. */
SFA_FUNC(08909F9C, set_194_1) { *B(ARG(0) + 194) = 1; RETURN(1); }

/* (fighter): +628, +629, +639 cleared. */
SFA_FUNC(0885C2B4, clear_628_629_639) { gaddr f = ARG(0); *B(f + 639) = 0; *B(f + 629) = 0; *B(f + 628) = 0; }

/* (fighter): 1 while +536 is 0. */
SFA_FUNC(088EF41C, no_536_a) { RETURN(*B(ARG(0) + 536) == 0); }

SFA_FUNC(088F7E74, no_536_b) { RETURN(*B(ARG(0) + 536) == 0); }

SFA_FUNC(0892AE74, no_536_c) { RETURN(*B(ARG(0) + 536) == 0); }

SFA_FUNC(089A37B0, no_536_d) { RETURN(*B(ARG(0) + 536) == 0); }

/* (object): 1 while +73 is 0. */
SFA_FUNC(08994AD4, no_73) { RETURN(S8(ARG(0) + 73) == 0); }

/* (fighter): by its ISM (+386): set; not -1; not negative. */
SFA_FUNC(089A3798, ism_set) { RETURN(S8(ARG(0) + 386) != 0); }

SFA_FUNC(088EF40C, ism_not_minus_1) { RETURN(S8(ARG(0) + 386) + 1 != 0); }

SFA_FUNC(08906858, ism_not_negative) { RETURN(S8(ARG(0) + 386) >= 0); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)
#define WRAP10(back, fn) wrap(c, 0x10, 0, back, fn)

void f_0882319C(Cpu *c);
void f_088231C8(Cpu *c);
void f_088764A8(Cpu *c);
void f_088A0664(Cpu *c);
void f_088AD470(Cpu *c);
void f_088AE240(Cpu *c);
void f_088BCB9C(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

SFA_FUNC(088AED24, call_088231C8_i) { WRAP20(0x088AED34u, f_088231C8); }

/* 0x088764A8 */
SFA_FUNC(088F150C, call_088764A8_a) { WRAP20(0x088F151Cu, f_088764A8); }

SFA_FUNC(089A54C4, call_088764A8_c) { WRAP20(0x089A54D4u, f_088764A8); }

/* 0x088AE240 */
SFA_FUNC(088ADE9C, call_088AE240_a) { WRAP20(0x088ADEACu, f_088AE240); }

SFA_FUNC(088ADF60, call_088AE240_b) { WRAP20(0x088ADF70u, f_088AE240); }

SFA_FUNC(08858920, call_0882319C) { WRAP20(0x08858930u, f_0882319C); }

SFA_FUNC(088BCAE0, call_088BCB9C) { WRAP20(0x088BCAF0u, f_088BCB9C); }

SFA_FUNC(088D4354, call_088A0664) { WRAP10(0x088D4364u, f_088A0664); }

/* (x): 0x088AD470 / 0x088AD4DC with (x, 0). */
SFA_FUNC(088AD30C, call_088AD470_0) { ARG(1) = 0; WRAP20(0x088AD31Cu, f_088AD470); }

/* (object): the word at 0x08B027E0 counted down by 2, its +84 on by 1. */
SFA_FUNC(088A9A20, count_08B027E0_and_84) {
    *W(0x08B027E0u) -= 2;
    *W(ARG(0) + 84) += 1;
}



void f_089E0038(Cpu *c);
void f_089E0128(Cpu *c);

/* (record): 0x089E0038 / 0x089E0128 with its +33 / +41 when that is set. */
SFA_FUNC(089DE694, call_089E0038_by_33) {
    ARG(0) = (uint32_t)(int32_t)S8(ARG(0) + 33);
    if (ARG(0) != 0) WRAP10(0x089DE6B0u, f_089E0038);
}

SFA_FUNC(089DE798, call_089E0128_by_41) {
    ARG(0) = (uint32_t)(int32_t)S8(ARG(0) + 41);
    if (ARG(0) != 0) WRAP10(0x089DE7B4u, f_089E0128);
}



void f_089E11C8(Cpu *c);

static uint8_t inc8_tiny7(gaddr a) { uint8_t v = (uint8_t)(*B(a) + 1); *B(a) = v; return v; }

/* (object): +82 / +32 cleared, +4 on, and 16 colours copied from 0x092EEDC0 to 0x092E0160. */
SFA_FUNC(088AD784, step_on_4_copy_colours) {
    gaddr o = ARG(0);
    *H(o + 82) = 0;
    inc8_tiny7(o + 4);
    *H(o + 32) = 0;
    ARG(0) = 0x092E0160u; ARG(1) = 0x092EEDC0u; ARG(2) = 0x10;
    WRAP20(0x088AD7C0u, f_089E11C8);
}

