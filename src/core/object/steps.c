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
    ARG(1) = *W(o + 96);
    ARG(2) = (uint32_t)S8(o + 74);
    ARG(3) = *W(o + 100);
    *W(o + 96) = ARG(2);
    ARG(2) = *W(o + 28);
    *B(o + 74) = (uint8_t)ARG(1);
    *W(o + 100) = ARG(2);
    *W(o + 28) = ARG(3);
}

/* (fighter): 1 when its +386 passes (`any_set`: is clear; otherwise: is not above zero) and its
   +366 is at least `least`, else 0 (a1 and a0 left as the original leaves them). */
static void fighter_ready(Cpu *c, int any_set, int32_t least) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    if (any_set ? ARG(1) != 0 : (int32_t)ARG(1) > 0) { c->r[2] = 0; return; }
    ARG(0) = (int32_t)S16(f + 366) < least;
    c->r[2] = ARG(0) == 0;
}

static void fighter_not_1_at(Cpu *c, int32_t least) {
    gaddr f = ARG(0);
    ARG(1) = (uint32_t)S8(f + 386);
    c->r[2] = 0;
    if (ARG(1) == 1) return;
    ARG(0) = (int32_t)S16(f + 366) < least;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (fighter): 1 when its +600 is set, +386 is clear and +366 is at least 144, else 0. Two copies. */
static void fighter_600_ready_144(Cpu *c) {
    gaddr f = ARG(0);
    ARG(1) = *W(f + 600);
    c->r[2] = 0;
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S8(f + 386);
    if (ARG(1) != 0) return;
    ARG(0) = (int32_t)S16(f + 366) < 144;
    if (ARG(0) != 0) return;
    c->r[2] = 1;
}

/* (a0, fighter): the handler for the fighter's +255 (signed) from one of six tables at 0x08A22028 +
   0x1C n, called (0x20 frame; the handler left in a2, the table in a3). */
static void step_by_255(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(3) = table;
    ARG(2) = *W(((uint32_t)S8(ARG(1) + 255) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, ARG(2));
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
    c->r[31] = *W(c->r[29] + 20);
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
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): v0 = 1 after act when it has a partner (+600), its +386 is clear, its +366 is 144 or more
 * and chk says so; else v0 = 0 (0x20 frame). Two copies. */
static void act_if_partner_ready_at(Cpu *c, void (*chk)(Cpu *), void (*act)(Cpu *), uint32_t b_chk, uint32_t b_act) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 600);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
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
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) += 1;
    if (later) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)ARG(1) < 0) { c->r[31] = b[1]; f_0886469C(c); }
        else { c->r[31] = b[2]; f_08861848(c); }
        frame_out_tails454(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 1;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 696) = 0;
    ARG(1) = k; c->r[31] = b[0]; f_088616EC(c);
    frame_out_tails454(c);
}

SFA_FUNC(0895CE74, start_262_254_16ec_0_or_by_75) {
    static const uint32_t b[3] = { 0x0895CEB4u, 0x0895CED4u, 0x0895CEE8u };
    start_262_254_16ec_or_by_75_at(c, 0, b);
}



void f_088B0A50(Cpu *c);
void f_088B0AA8(Cpu *c);

static void frame_s0_out_tails455(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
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
    c->r[31] = *W(c->r[29] + 20);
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
    c->r[31] = *W(c->r[29] + 20);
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
    c->r[31] = *W(c->r[29] + 24);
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
    ARG(1) = 3;
    ARG(2) = x;
    ARG(3) = y;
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
    c->r[31] = *W(c->r[29] + 20);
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
    ARG(1) = 2; ARG(2) = 0x58; ARG(3) = 5; c->r[8] = 0xB;
    c->r[31] = seven ? 0x08830F30u : 0x08830F50u; f_0880A6CC(c);
    f_088D5E7C(c);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        if (ARG(0) != 0) { ARG(0) = 9; }
        else { ARG(0) = 3; }
        c->r[8] = ARG(0);
        ARG(0) = 0x089FE0E0u; ARG(1) = 3; ARG(2) = 0x90; ARG(3) = 0xAD;
        f_0880A6CC(c);
        ARG(0) = 0x089FE0F8u; ARG(1) = 3; ARG(2) = 0x90; ARG(3) = 0xBD; c->r[8] = c->r[16];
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

