/* More step dispatchers (step.h), the plain kind: the ones the fighter scenarios
 * (tests/scenarios/fighters_*.txt, 0.164.0) reach, most of them a character's own move steps. Each
 * calls the handler its table holds for a step number of its first argument, with the arguments it was
 * given (run_step: the step, the table, the register the original leaves the handler in, 5 or 6, and
 * the call's return address; run_step_with: the handler also gets the owner, a pointer the object holds).
 *
 * One line each, in address order, as in steps.c; written from the translations by matching their
 * one shape exactly. The names carry the address until the object each belongs to is named.
 */
#include "step.h"

#include "../guest_mem.h"
SFA_FUNC(08858124, step_08858124) { run_step(c, *B(ARG(0) + 7), 0x08A17240u, 6, 0x0885814Cu); }
SFA_FUNC(08858208, step_08858208) { run_step(c, *B(ARG(0) + 7), 0x08A17254u, 6, 0x08858230u); }
SFA_FUNC(0885E4E4, step_0885E4E4) { run_step(c, *B(ARG(0) + 7), 0x08A19314u, 5, 0x0885E50Cu); }
SFA_FUNC(0885E600, step_0885E600) { run_step(c, *B(ARG(0) + 7), 0x08A1931Cu, 5, 0x0885E628u); }
SFA_FUNC(0888030C, step_0888030C) { run_step(c, *B(ARG(0) + 4), 0x08A249E8u, 5, 0x08880334u); }
SFA_FUNC(088EF4EC, step_088EF4EC) { run_step(c, *B(ARG(0) + 7), 0x08A43A98u, 5, 0x088EF514u); }
SFA_FUNC(088F021C, step_088F021C) { run_step(c, *B(ARG(0) + 7), 0x08A43B38u, 5, 0x088F0244u); }
SFA_FUNC(088F0938, step_088F0938) { run_step(c, *B(ARG(0) + 7), 0x08A43B7Cu, 5, 0x088F0960u); }
SFA_FUNC(088F1B44, step_088F1B44) { run_step(c, *B(ARG(0) + 4), 0x08A43C90u, 5, 0x088F1B6Cu); }
SFA_FUNC(088F33FC, step_088F33FC) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A4543Cu, 5, 0x088F3424u); }
SFA_FUNC(088F3430, step_088F3430) { run_step(c, *B(ARG(0) + 7), 0x08A4546Cu, 5, 0x088F3458u); }
SFA_FUNC(088F3770, step_088F3770) { run_step(c, *B(ARG(0) + 7), 0x08A454B4u, 5, 0x088F3798u); }
SFA_FUNC(088F39DC, step_088F39DC) { run_step(c, *B(ARG(0) + 7), 0x08A454C0u, 5, 0x088F3A04u); }
SFA_FUNC(088F4CD4, step_088F4CD4) { run_step(c, *B(ARG(0) + 7), 0x08A45594u, 5, 0x088F4CFCu); }
SFA_FUNC(088F590C, step_088F590C) { run_step(c, *B(ARG(0) + 4), 0x08A455F8u, 5, 0x088F5934u); }
SFA_FUNC(088F5A34, step_088F5A34) { run_step(c, *B(ARG(0) + 5), 0x08A45614u, 5, 0x088F5A5Cu); }
SFA_FUNC(088F8060, step_088F8060) { run_step(c, *B(ARG(0) + 7), 0x08A496C0u, 5, 0x088F8088u); }
SFA_FUNC(088F85B4, step_088F85B4) { run_step(c, *B(ARG(0) + 7), 0x08A496FCu, 5, 0x088F85DCu); }
SFA_FUNC(088F8E68, step_088F8E68) { run_step(c, *B(ARG(0) + 7), 0x08A4975Cu, 5, 0x088F8E90u); }
SFA_FUNC(088F9BE0, step_088F9BE0) { run_step(c, *B(ARG(0) + 7), 0x08A497E4u, 5, 0x088F9C08u); }
SFA_FUNC(088FA4A0, step_088FA4A0) { run_step(c, *B(ARG(0) + 7), 0x08A4981Cu, 5, 0x088FA4C8u); }
SFA_FUNC(088FDBBC, step_088FDBBC) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A4B9ACu, 5, 0x088FDBE4u); }
SFA_FUNC(088FDC24, step_088FDC24) { run_step(c, *B(ARG(0) + 7), 0x08A4B9FCu, 5, 0x088FDC4Cu); }
SFA_FUNC(088FDE00, step_088FDE00) { run_step(c, *B(ARG(0) + 7), 0x08A4BA14u, 5, 0x088FDE28u); }
SFA_FUNC(088FDEF4, step_088FDEF4) { run_step(c, (uint32_t)S8(ARG(0) + 194), 0x08A4BA20u, 5, 0x088FDF1Cu); }
SFA_FUNC(088FDF90, step_088FDF90) { run_step(c, *B(ARG(0) + 7), 0x08A4BA68u, 5, 0x088FDFB8u); }
SFA_FUNC(088FE1F0, step_088FE1F0) { run_step(c, *B(ARG(0) + 7), 0x08A4BA90u, 5, 0x088FE218u); }
SFA_FUNC(088FF24C, step_088FF24C) { run_step(c, *B(ARG(0) + 7), 0x08A4BB6Cu, 5, 0x088FF274u); }
SFA_FUNC(08900444, step_08900444) { run_step_with(c, *B(ARG(0) + 4), 0x08A4BC20u, *W(ARG(0) + 88), 0x08900470u); }
SFA_FUNC(08900908, step_08900908) { run_step(c, *B(ARG(0) + 4), 0x08A4BC50u, 5, 0x08900930u); }
SFA_FUNC(08900A64, step_08900A64) { run_step(c, *B(ARG(0) + 5), 0x08A4BC78u, 5, 0x08900A8Cu); }
SFA_FUNC(08902528, step_08902528) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A514A8u, 5, 0x08902550u); }
SFA_FUNC(0890255C, step_0890255C) { run_step(c, *B(ARG(0) + 7), 0x08A514DCu, 5, 0x08902584u); }
SFA_FUNC(08902A2C, step_08902A2C) { run_step(c, *B(ARG(0) + 7), 0x08A514F4u, 5, 0x08902A54u); }
SFA_FUNC(089034E4, step_089034E4) { run_step(c, *B(ARG(0) + 7), 0x08A51584u, 5, 0x0890350Cu); }
SFA_FUNC(08903728, step_08903728) { run_step(c, *B(ARG(0) + 7), 0x08A51590u, 5, 0x08903750u); }
SFA_FUNC(08903BC8, step_08903BC8) { run_step(c, *B(ARG(0) + 7), 0x08A51614u, 5, 0x08903BF0u); }
SFA_FUNC(08903E98, step_08903E98) { run_step(c, *B(ARG(0) + 7), 0x08A51660u, 5, 0x08903EC0u); }
SFA_FUNC(08904B44, step_08904B44) { run_step(c, *B(ARG(0) + 4), 0x08A516B0u, 5, 0x08904B6Cu); }
SFA_FUNC(08904EA8, step_08904EA8) { run_step(c, *B(ARG(0) + 4), 0x08A516ECu, 5, 0x08904ED0u); }
SFA_FUNC(08904FEC, step_08904FEC) { run_step_with(c, *B(ARG(0) + 4), 0x08A516FCu, *W(ARG(0) + 88), 0x08905018u); }
SFA_FUNC(089051F0, step_089051F0) { run_step(c, *B(ARG(0) + 4), 0x08A5170Cu, 5, 0x08905218u); }
SFA_FUNC(08906B2C, step_08906B2C) { run_step(c, *B(ARG(0) + 7), 0x08A53970u, 5, 0x08906B54u); }
SFA_FUNC(0890716C, step_0890716C) { run_step(c, (uint32_t)S8(ARG(0) + 194), 0x08A539E8u, 5, 0x08907194u); }
SFA_FUNC(08907208, step_08907208) { run_step(c, *B(ARG(0) + 7), 0x08A53A34u, 5, 0x08907230u); }
SFA_FUNC(08907488, step_08907488) { run_step(c, (uint32_t)S8(ARG(0) + 194), 0x08A53A60u, 5, 0x089074B0u); }
SFA_FUNC(08907524, step_08907524) { run_step(c, *B(ARG(0) + 7), 0x08A53A9Cu, 5, 0x0890754Cu); }
SFA_FUNC(0890A7A4, step_0890A7A4) { run_step(c, *B(ARG(0) + 7), 0x08A58368u, 5, 0x0890A7CCu); }
SFA_FUNC(0890D548, step_0890D548) { run_step(c, *B(ARG(0) + 4), 0x08A584C0u, 5, 0x0890D570u); }
SFA_FUNC(0890E15C, step_0890E15C) { run_step(c, *B(ARG(0) + 7), 0x08A5ACA0u, 5, 0x0890E184u); }
SFA_FUNC(089105BC, step_089105BC) { run_step(c, *B(ARG(0) + 7), 0x08A5AD7Cu, 5, 0x089105E4u); }
SFA_FUNC(08910C20, step_08910C20) { run_step(c, *B(ARG(0) + 7), 0x08A5ADCCu, 5, 0x08910C48u); }
SFA_FUNC(089111BC, step_089111BC) { run_step(c, *B(ARG(0) + 7), 0x08A5ADF4u, 5, 0x089111E4u); }
SFA_FUNC(08911F48, step_08911F48) { run_step(c, *B(ARG(0) + 7), 0x08A5AE9Cu, 5, 0x08911F70u); }
SFA_FUNC(0891213C, step_0891213C) { run_step(c, *B(ARG(0) + 7), 0x08A5AED8u, 5, 0x08912164u); }
SFA_FUNC(089131E4, step_089131E4) { run_step(c, *B(ARG(0) + 3), 0x08A5AF68u, 5, 0x0891320Cu); }
SFA_FUNC(08913218, step_08913218) { run_step(c, *B(ARG(0) + 4), 0x08A5AFB8u, 5, 0x08913240u); }
SFA_FUNC(089153B8, step_089153B8) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A5FF08u, 5, 0x089153E0u); }
SFA_FUNC(089153EC, step_089153EC) { run_step(c, *B(ARG(0) + 7), 0x08A5FF30u, 5, 0x08915414u); }
SFA_FUNC(0891795C, step_0891795C) { run_step_with(c, *B(ARG(0) + 4), 0x08A60060u, *W(ARG(0) + 88), 0x08917988u); }
SFA_FUNC(08917B10, step_08917B10) { run_step(c, *B(ARG(0) + 4), 0x08A60070u, 5, 0x08917B38u); }
SFA_FUNC(0891960C, step_0891960C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A64354u, 5, 0x08919634u); }
SFA_FUNC(0891B6F4, step_0891B6F4) { run_step(c, *B(ARG(0) + 7), 0x08A644A4u, 5, 0x0891B71Cu); }
SFA_FUNC(0891C598, step_0891C598) { run_step(c, *B(ARG(0) + 4), 0x08A64510u, 5, 0x0891C5C0u); }
SFA_FUNC(0891CF20, step_0891CF20) { run_step(c, *B(ARG(0) + 4), 0x08A64610u, 5, 0x0891CF48u); }
SFA_FUNC(0891D04C, step_0891D04C) { run_step(c, *B(ARG(0) + 4), 0x08A64620u, 5, 0x0891D074u); }
SFA_FUNC(0891F7DC, step_0891F7DC) { run_step(c, *B(ARG(0) + 6), 0x08A66C44u, 5, 0x0891F804u); }
SFA_FUNC(0892109C, step_0892109C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A66D3Cu, 5, 0x089210C4u); }
SFA_FUNC(089210D0, step_089210D0) { run_step(c, *B(ARG(0) + 7), 0x08A66D6Cu, 5, 0x089210F8u); }
SFA_FUNC(0892126C, step_0892126C) { run_step(c, *B(ARG(0) + 7), 0x08A66D78u, 5, 0x08921294u); }
SFA_FUNC(089219E0, step_089219E0) { run_step(c, *B(ARG(0) + 7), 0x08A66D98u, 5, 0x08921A08u); }
SFA_FUNC(08921BBC, step_08921BBC) { run_step(c, *B(ARG(0) + 7), 0x08A66DA4u, 5, 0x08921BE4u); }
SFA_FUNC(08922760, step_08922760) { run_step(c, *B(ARG(0) + 7), 0x08A66E04u, 5, 0x08922788u); }
SFA_FUNC(089238CC, step_089238CC) { run_step(c, *B(ARG(0) + 4), 0x08A66E88u, 5, 0x089238F4u); }
SFA_FUNC(08923A10, step_08923A10) { run_step(c, *B(ARG(0) + 5), 0x08A66EA8u, 5, 0x08923A38u); }
SFA_FUNC(089240C0, step_089240C0) { run_step(c, *B(ARG(0) + 4), 0x08A66EECu, 5, 0x089240E8u); }
SFA_FUNC(089242C0, step_089242C0) { run_step(c, *B(ARG(0) + 4), 0x08A66EFCu, 5, 0x089242E8u); }
SFA_FUNC(0892459C, step_0892459C) { run_step(c, *B(ARG(0) + 4), 0x08A66F24u, 5, 0x089245C4u); }
SFA_FUNC(08924A88, step_08924A88) { run_step(c, *B(ARG(0) + 7), 0x08A6A2F0u, 5, 0x08924AB0u); }
SFA_FUNC(08925970, step_08925970) { run_step(c, *B(ARG(0) + 7), 0x08A6A38Cu, 5, 0x08925998u); }
SFA_FUNC(08926658, step_08926658) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A6A3C4u, 5, 0x08926680u); }
SFA_FUNC(0892668C, step_0892668C) { run_step(c, *B(ARG(0) + 7), 0x08A6A3F8u, 5, 0x089266B4u); }
SFA_FUNC(08926BDC, step_08926BDC) { run_step(c, *B(ARG(0) + 7), 0x08A6A454u, 5, 0x08926C04u); }
SFA_FUNC(08926D14, step_08926D14) { run_step(c, *B(ARG(0) + 7), 0x08A6A464u, 5, 0x08926D3Cu); }
SFA_FUNC(08926E4C, step_08926E4C) { run_step(c, *B(ARG(0) + 7), 0x08A6A474u, 5, 0x08926E74u); }
SFA_FUNC(089273CC, step_089273CC) { run_step(c, *B(ARG(0) + 7), 0x08A6A4C0u, 5, 0x089273F4u); }
SFA_FUNC(08928634, step_08928634) { run_step(c, *B(ARG(0) + 4), 0x08A6A584u, 5, 0x0892865Cu); }
SFA_FUNC(089287C8, step_089287C8) { run_step(c, *B(ARG(0) + 5), 0x08A6A5C4u, 5, 0x089287F0u); }
SFA_FUNC(08928A30, step_08928A30) { run_step_with(c, *B(ARG(0) + 4), 0x08A6A5F0u, *W(ARG(0) + 88), 0x08928A5Cu); }
SFA_FUNC(0892B99C, step_0892B99C) { run_step(c, *B(ARG(0) + 7), 0x08A6BDF4u, 5, 0x0892B9C4u); }
SFA_FUNC(0892C238, step_0892C238) { run_step(c, *B(ARG(0) + 7), 0x08A6BE2Cu, 5, 0x0892C260u); }
SFA_FUNC(089305B8, step_089305B8) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A6DAC4u, 5, 0x089305E0u); }
SFA_FUNC(089305EC, step_089305EC) { run_step(c, *B(ARG(0) + 7), 0x08A6DAF4u, 5, 0x08930614u); }
SFA_FUNC(08930DFC, step_08930DFC) { run_step(c, *B(ARG(0) + 7), 0x08A6DB34u, 5, 0x08930E24u); }
SFA_FUNC(08931064, step_08931064) { run_step(c, *B(ARG(0) + 7), 0x08A6DB50u, 5, 0x0893108Cu); }
SFA_FUNC(0893122C, step_0893122C) { run_step(c, *B(ARG(0) + 7), 0x08A6DB6Cu, 5, 0x08931254u); }
SFA_FUNC(089314A4, step_089314A4) { run_step(c, *B(ARG(0) + 7), 0x08A6DB8Cu, 5, 0x089314CCu); }
SFA_FUNC(08931884, step_08931884) { run_step(c, *B(ARG(0) + 7), 0x08A6DBBCu, 5, 0x089318ACu); }
SFA_FUNC(08931B4C, step_08931B4C) { run_step(c, *B(ARG(0) + 7), 0x08A6DBD8u, 5, 0x08931B74u); }
SFA_FUNC(08932F44, step_08932F44) { run_step(c, *B(ARG(0) + 4), 0x08A6DCE4u, 5, 0x08932F6Cu); }
SFA_FUNC(089330A8, step_089330A8) { run_step(c, *B(ARG(0) + 5), 0x08A6DD14u, 5, 0x089330D0u); }
SFA_FUNC(08935A2C, step_08935A2C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A70770u, 5, 0x08935A54u); }
SFA_FUNC(08935A60, step_08935A60) { run_step(c, *B(ARG(0) + 7), 0x08A707ACu, 5, 0x08935A88u); }
SFA_FUNC(08935F88, step_08935F88) { run_step(c, *B(ARG(0) + 7), 0x08A707E0u, 5, 0x08935FB0u); }
SFA_FUNC(08936B88, step_08936B88) { run_step(c, *B(ARG(0) + 7), 0x08A70878u, 5, 0x08936BB0u); }
SFA_FUNC(08936E58, step_08936E58) { run_step(c, *B(ARG(0) + 7), 0x08A70890u, 5, 0x08936E80u); }
SFA_FUNC(08938458, step_08938458) { run_step(c, *B(ARG(0) + 7), 0x08A70928u, 5, 0x08938480u); }
SFA_FUNC(08938758, step_08938758) { run_step(c, *B(ARG(0) + 7), 0x08A7096Cu, 5, 0x08938780u); }
SFA_FUNC(0893A3C8, step_0893A3C8) { run_step(c, *B(ARG(0) + 4), 0x08A70B18u, 5, 0x0893A3F0u); }
SFA_FUNC(0893A4E0, step_0893A4E0) { run_step(c, *B(ARG(0) + 5), 0x08A70B28u, 5, 0x0893A508u); }
SFA_FUNC(0893AA10, step_0893AA10) { run_step(c, *B(ARG(0) + 4), 0x08A70B98u, 5, 0x0893AA38u); }
SFA_FUNC(0893ACAC, step_0893ACAC) { run_step(c, *B(ARG(0) + 5), 0x08A70BE8u, 5, 0x0893ACD4u); }
SFA_FUNC(0893B490, step_0893B490) { run_step(c, *B(ARG(0) + 4), 0x08A70C5Cu, 5, 0x0893B4B8u); }
SFA_FUNC(0893BC88, step_0893BC88) { run_step(c, (uint32_t)S8(ARG(0) + 192), 0x08A74344u, 5, 0x0893BCB0u); }
SFA_FUNC(0893BCF8, step_0893BCF8) { run_step(c, (uint32_t)S8(ARG(0) + 194), 0x08A74350u, 5, 0x0893BD20u); }
SFA_FUNC(0893C02C, step_0893C02C) { run_step(c, *B(ARG(0) + 7), 0x08A74378u, 5, 0x0893C054u); }
SFA_FUNC(0893C140, step_0893C140) { run_step(c, *B(ARG(0) + 7), 0x08A74384u, 5, 0x0893C168u); }
SFA_FUNC(0893DDA4, step_0893DDA4) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A74430u, 5, 0x0893DDCCu); }
SFA_FUNC(0893DDD8, step_0893DDD8) { run_step(c, *B(ARG(0) + 7), 0x08A74468u, 5, 0x0893DE00u); }
SFA_FUNC(0893E0E8, step_0893E0E8) { run_step(c, *B(ARG(0) + 7), 0x08A74484u, 5, 0x0893E110u); }
SFA_FUNC(0893E384, step_0893E384) { run_step(c, *B(ARG(0) + 7), 0x08A74490u, 5, 0x0893E3ACu); }
SFA_FUNC(0893E548, step_0893E548) { run_step(c, *B(ARG(0) + 7), 0x08A744A0u, 5, 0x0893E570u); }
SFA_FUNC(0893EF14, step_0893EF14) { run_step(c, *B(ARG(0) + 7), 0x08A744F4u, 5, 0x0893EF3Cu); }
SFA_FUNC(0894096C, step_0894096C) { run_step(c, *B(ARG(0) + 4), 0x08A745FCu, 5, 0x08940994u); }
SFA_FUNC(08940A94, step_08940A94) { run_step(c, *B(ARG(0) + 5), 0x08A7461Cu, 5, 0x08940ABCu); }
SFA_FUNC(08940ED8, step_08940ED8) { run_step(c, *B(ARG(0) + 4), 0x08A74648u, 5, 0x08940F00u); }
SFA_FUNC(08940FA8, step_08940FA8) { run_step(c, *B(ARG(0) + 5), 0x08A74658u, 5, 0x08940FD0u); }
SFA_FUNC(08941AB4, step_08941AB4) { run_step(c, *B(ARG(0) + 4), 0x08A746F0u, 5, 0x08941ADCu); }
SFA_FUNC(08941B14, step_08941B14) { run_step(c, *B(ARG(0) + 5), 0x08A74700u, 5, 0x08941B3Cu); }
SFA_FUNC(08942894, step_08942894) { run_step(c, *B(ARG(0) + 7), 0x08A764A0u, 5, 0x089428BCu); }
SFA_FUNC(08943A4C, step_08943A4C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A764C4u, 5, 0x08943A74u); }
SFA_FUNC(08943DC0, step_08943DC0) { run_step(c, *B(ARG(0) + 7), 0x08A76500u, 5, 0x08943DE8u); }
SFA_FUNC(08943E64, step_08943E64) { run_step(c, *B(ARG(0) + 7), 0x08A76510u, 5, 0x08943E8Cu); }
SFA_FUNC(08944154, step_08944154) { run_step(c, *B(ARG(0) + 7), 0x08A76520u, 5, 0x0894417Cu); }
SFA_FUNC(089443DC, step_089443DC) { run_step(c, *B(ARG(0) + 7), 0x08A76530u, 5, 0x08944404u); }
SFA_FUNC(089448C8, step_089448C8) { run_step(c, *B(ARG(0) + 7), 0x08A76550u, 5, 0x089448F0u); }
SFA_FUNC(08944DF8, step_08944DF8) { run_step(c, *B(ARG(0) + 7), 0x08A76574u, 5, 0x08944E20u); }
SFA_FUNC(089475E0, step_089475E0) { run_step(c, *B(ARG(0) + 6), 0x08A766A8u, 5, 0x08947608u); }
SFA_FUNC(08947BFC, step_08947BFC) { run_step_with(c, *B(ARG(0) + 4), 0x08A766D4u, *W(ARG(0) + 88), 0x08947C28u); }
SFA_FUNC(08947D7C, step_08947D7C) { run_step(c, *B(ARG(0) + 4), 0x08A766E4u, 5, 0x08947DA4u); }
SFA_FUNC(08948768, step_08948768) { run_step(c, *B(ARG(0) + 7), 0x08A79020u, 5, 0x08948790u); }
SFA_FUNC(08949EB4, step_08949EB4) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A7907Cu, 5, 0x08949EDCu); }
SFA_FUNC(08949EE8, step_08949EE8) { run_step(c, *B(ARG(0) + 7), 0x08A790B0u, 5, 0x08949F10u); }
SFA_FUNC(0895D078, step_0895D078) { run_step(c, *B(ARG(0) + 7), 0x08A859F8u, 5, 0x0895D0A0u); }
SFA_FUNC(0895D458, step_0895D458) { run_step(c, *B(ARG(0) + 7), 0x08A85A2Cu, 5, 0x0895D480u); }
SFA_FUNC(0895E66C, step_0895E66C) { run_step(c, *B(ARG(0) + 7), 0x08A85B64u, 5, 0x0895E694u); }
SFA_FUNC(0895EC64, step_0895EC64) { run_step(c, *B(ARG(0) + 7), 0x08A85BB4u, 5, 0x0895EC8Cu); }
SFA_FUNC(08961CC8, step_08961CC8) { run_step(c, *B(ARG(0) + 6), 0x08A8A7DCu, 5, 0x08961CF0u); }
SFA_FUNC(08963624, step_08963624) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A8A87Cu, 5, 0x0896364Cu); }
SFA_FUNC(08963658, step_08963658) { run_step(c, *B(ARG(0) + 7), 0x08A8A8B8u, 5, 0x08963680u); }
SFA_FUNC(089639A4, step_089639A4) { run_step(c, *B(ARG(0) + 7), 0x08A8A8E8u, 5, 0x089639CCu); }
SFA_FUNC(08963CA4, step_08963CA4) { run_step(c, *B(ARG(0) + 7), 0x08A8A8F4u, 5, 0x08963CCCu); }
SFA_FUNC(089642FC, step_089642FC) { run_step(c, *B(ARG(0) + 7), 0x08A8A940u, 5, 0x08964324u); }
SFA_FUNC(08964CD4, step_08964CD4) { run_step(c, *B(ARG(0) + 7), 0x08A8A99Cu, 5, 0x08964CFCu); }
SFA_FUNC(089653DC, step_089653DC) { run_step(c, *B(ARG(0) + 7), 0x08A8A9D0u, 5, 0x08965404u); }
SFA_FUNC(08965B88, step_08965B88) { run_step(c, *B(ARG(0) + 4), 0x08A8AA2Cu, 5, 0x08965BB0u); }
SFA_FUNC(08965D58, step_08965D58) { run_step(c, *B(ARG(0) + 5), 0x08A8AA94u, 5, 0x08965D80u); }
SFA_FUNC(089679F0, step_089679F0) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A8B7C0u, 5, 0x08967A18u); }
SFA_FUNC(08968138, step_08968138) { run_step(c, *B(ARG(0) + 7), 0x08A8B83Cu, 5, 0x08968160u); }
SFA_FUNC(08968724, step_08968724) { run_step(c, *B(ARG(0) + 7), 0x08A8B8A4u, 5, 0x0896874Cu); }
SFA_FUNC(08968A40, step_08968A40) { run_step(c, *B(ARG(0) + 7), 0x08A8B8CCu, 5, 0x08968A68u); }
SFA_FUNC(08968CC8, step_08968CC8) { run_step(c, *B(ARG(0) + 7), 0x08A8B918u, 5, 0x08968CF0u); }
SFA_FUNC(08969254, step_08969254) { run_step(c, *B(ARG(0) + 7), 0x08A8B95Cu, 5, 0x0896927Cu); }
SFA_FUNC(089696DC, step_089696DC) { run_step(c, *B(ARG(0) + 7), 0x08A8B978u, 5, 0x08969704u); }
SFA_FUNC(0896AE48, step_0896AE48) { run_step(c, *B(ARG(0) + 7), 0x08A8DCC8u, 5, 0x0896AE70u); }
SFA_FUNC(0896CBEC, step_0896CBEC) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A8DDE0u, 5, 0x0896CC14u); }
SFA_FUNC(0896D198, step_0896D198) { run_step(c, *B(ARG(0) + 7), 0x08A8DE44u, 5, 0x0896D1C0u); }
SFA_FUNC(0896D5C8, step_0896D5C8) { run_step(c, *B(ARG(0) + 7), 0x08A8DE6Cu, 5, 0x0896D5F0u); }
SFA_FUNC(0896D89C, step_0896D89C) { run_step(c, *B(ARG(0) + 7), 0x08A8DE90u, 5, 0x0896D8C4u); }
SFA_FUNC(0896DE9C, step_0896DE9C) { run_step(c, *B(ARG(0) + 7), 0x08A8DED0u, 5, 0x0896DEC4u); }
SFA_FUNC(0896E2D4, step_0896E2D4) { run_step(c, *B(ARG(0) + 7), 0x08A8DF2Cu, 5, 0x0896E2FCu); }
SFA_FUNC(0896E574, step_0896E574) { run_step(c, *B(ARG(0) + 7), 0x08A8DF9Cu, 5, 0x0896E59Cu); }
SFA_FUNC(0896F708, step_0896F708) { run_step(c, *B(ARG(0) + 4), 0x08A8E01Cu, 5, 0x0896F730u); }
SFA_FUNC(0896FA38, step_0896FA38) { run_step(c, *B(ARG(0) + 4), 0x08A8E068u, 5, 0x0896FA60u); }
SFA_FUNC(0896FC54, step_0896FC54) { run_step(c, *B(ARG(0) + 6), 0x08A8E08Cu, 5, 0x0896FC7Cu); }
SFA_FUNC(08970310, step_08970310) { run_step(c, *B(ARG(0) + 5), 0x08A8E160u, 5, 0x08970338u); }
SFA_FUNC(08970488, step_08970488) { run_step(c, *B(ARG(0) + 3), 0x08A8E170u, 5, 0x089704B0u); }
SFA_FUNC(08971604, step_08971604) { run_step(c, *B(ARG(0) + 4), 0x08A8E40Cu, 5, 0x0897162Cu); }
SFA_FUNC(0897171C, step_0897171C) { run_step(c, *B(ARG(0) + 5), 0x08A8E41Cu, 5, 0x08971744u); }
SFA_FUNC(089717A0, step_089717A0) { run_step(c, *B(ARG(0) + 4), 0x08A8E428u, 5, 0x089717C8u); }
SFA_FUNC(08971890, step_08971890) { run_step(c, *B(ARG(0) + 4), 0x08A8E438u, 5, 0x089718B8u); }
SFA_FUNC(08971DE8, step_08971DE8) { run_step(c, *B(ARG(0) + 4), 0x08A8E4B0u, 5, 0x08971E10u); }
SFA_FUNC(08973BD8, step_08973BD8) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A8FFF8u, 5, 0x08973C00u); }
SFA_FUNC(08973D8C, step_08973D8C) { run_step(c, *B(ARG(0) + 7), 0x08A90048u, 5, 0x08973DB4u); }
SFA_FUNC(08974248, step_08974248) { run_step(c, *B(ARG(0) + 7), 0x08A90098u, 5, 0x08974270u); }
SFA_FUNC(08976614, step_08976614) { run_step(c, *B(ARG(0) + 7), 0x08A901A0u, 5, 0x0897663Cu); }
SFA_FUNC(08976808, step_08976808) { run_step(c, *B(ARG(0) + 7), 0x08A901C4u, 5, 0x08976830u); }
SFA_FUNC(0897704C, step_0897704C) { run_step(c, *B(ARG(0) + 7), 0x08A90250u, 5, 0x08977074u); }
SFA_FUNC(0897A95C, step_0897A95C) { run_step(c, *B(ARG(0) + 7), 0x08A92490u, 5, 0x0897A984u); }
SFA_FUNC(0897C60C, step_0897C60C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A9255Cu, 5, 0x0897C634u); }
SFA_FUNC(0897CDB8, step_0897CDB8) { run_step(c, *B(ARG(0) + 7), 0x08A925FCu, 5, 0x0897CDE0u); }
SFA_FUNC(0897CF80, step_0897CF80) { run_step(c, *B(ARG(0) + 7), 0x08A9261Cu, 5, 0x0897CFA8u); }
SFA_FUNC(089808FC, step_089808FC) { run_step(c, *B(ARG(0) + 4), 0x08A92874u, 5, 0x08980924u); }
SFA_FUNC(08980930, step_08980930) { run_step(c, *B(ARG(0) + 5), 0x08A92884u, 5, 0x08980958u); }
SFA_FUNC(08980CA8, step_08980CA8) { run_step(c, *B(ARG(0) + 4), 0x08A928A4u, 5, 0x08980CD0u); }
SFA_FUNC(08981B20, step_08981B20) { run_step_with(c, *B(ARG(0) + 4), 0x08A9290Cu, *W(ARG(0) + 88), 0x08981B4Cu); }
SFA_FUNC(08987860, step_08987860) { run_step(c, *B(ARG(0) + 4), 0x08A9476Cu, 5, 0x08987888u); }
SFA_FUNC(089894C4, step_089894C4) { run_step(c, *B(ARG(0) + 7), 0x08A955ECu, 5, 0x089894ECu); }
SFA_FUNC(0898A994, step_0898A994) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A95678u, 5, 0x0898A9BCu); }
SFA_FUNC(0898AB48, step_0898AB48) { run_step(c, *B(ARG(0) + 7), 0x08A956B8u, 5, 0x0898AB70u); }
SFA_FUNC(0898B160, step_0898B160) { run_step(c, *B(ARG(0) + 7), 0x08A9570Cu, 5, 0x0898B188u); }
SFA_FUNC(0898B5B8, step_0898B5B8) { run_step(c, *B(ARG(0) + 7), 0x08A95750u, 5, 0x0898B5E0u); }
SFA_FUNC(0898BFD4, step_0898BFD4) { run_step(c, *B(ARG(0) + 7), 0x08A957E4u, 5, 0x0898BFFCu); }
SFA_FUNC(0898F32C, step_0898F32C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A965B0u, 5, 0x0898F354u); }
SFA_FUNC(0898F658, step_0898F658) { run_step(c, *B(ARG(0) + 7), 0x08A96608u, 5, 0x0898F680u); }
SFA_FUNC(0898FA40, step_0898FA40) { run_step(c, *B(ARG(0) + 7), 0x08A96654u, 5, 0x0898FA68u); }
SFA_FUNC(0898FC50, step_0898FC50) { run_step(c, *B(ARG(0) + 7), 0x08A96694u, 5, 0x0898FC78u); }
SFA_FUNC(0899087C, step_0899087C) { run_step(c, *B(ARG(0) + 7), 0x08A96758u, 5, 0x089908A4u); }
SFA_FUNC(08991360, step_08991360) { run_step(c, *B(ARG(0) + 7), 0x08A967D8u, 5, 0x08991388u); }
SFA_FUNC(089955CC, step_089955CC) { run_step(c, *B(ARG(0) + 7), 0x08A987B8u, 5, 0x089955F4u); }
SFA_FUNC(0899672C, step_0899672C) { run_step(c, *B(ARG(0) + 7), 0x08A988F8u, 5, 0x08996754u); }
SFA_FUNC(0899B6E4, step_0899B6E4) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A9ADC4u, 5, 0x0899B70Cu); }
SFA_FUNC(0899BABC, step_0899BABC) { run_step(c, *B(ARG(0) + 7), 0x08A9ADFCu, 5, 0x0899BAE4u); }
SFA_FUNC(0899BC8C, step_0899BC8C) { run_step(c, *B(ARG(0) + 7), 0x08A9AE24u, 5, 0x0899BCB4u); }
SFA_FUNC(0899BD68, step_0899BD68) { run_step(c, *B(ARG(0) + 7), 0x08A9AE30u, 5, 0x0899BD90u); }
SFA_FUNC(0899C1CC, step_0899C1CC) { run_step(c, *B(ARG(0) + 7), 0x08A9AE8Cu, 5, 0x0899C1F4u); }
SFA_FUNC(0899CF98, step_0899CF98) { run_step_with(c, *B(ARG(0) + 4), 0x08A9AF28u, *W(ARG(0) + 88), 0x0899CFC4u); }
SFA_FUNC(0899D2AC, step_0899D2AC) { run_step(c, *B(ARG(0) + 4), 0x08A9AF38u, 5, 0x0899D2D4u); }
SFA_FUNC(0899D448, step_0899D448) { run_step(c, *B(ARG(0) + 5), 0x08A9AF84u, 5, 0x0899D470u); }
SFA_FUNC(0899F954, step_0899F954) { run_step(c, *B(ARG(0) + 7), 0x08A9BF64u, 5, 0x0899F97Cu); }
SFA_FUNC(0899FF64, step_0899FF64) { run_step(c, *B(ARG(0) + 7), 0x08A9C020u, 5, 0x0899FF8Cu); }
SFA_FUNC(089A2038, step_089A2038) { run_step_with(c, *B(ARG(0) + 4), 0x08A9C158u, *W(ARG(0) + 88), 0x089A2064u); }
SFA_FUNC(089A21E8, step_089A21E8) { run_step_with(c, *B(ARG(0) + 4), 0x08A9C168u, *W(ARG(0) + 88), 0x089A2214u); }
SFA_FUNC(089A22B8, step_089A22B8) { run_step(c, *B(ARG(0) + 3), 0x08A9C184u, 6, 0x089A22E0u); }
SFA_FUNC(089A3BD8, step_089A3BD8) { run_step(c, *B(ARG(0) + 7), 0x08A9D55Cu, 5, 0x089A3C00u); }
SFA_FUNC(089A4434, step_089A4434) { run_step(c, *B(ARG(0) + 7), 0x08A9D660u, 5, 0x089A445Cu); }
SFA_FUNC(089A4770, step_089A4770) { run_step(c, *B(ARG(0) + 7), 0x08A9D6C4u, 5, 0x089A4798u); }
SFA_FUNC(089A4ABC, step_089A4ABC) { run_step(c, *B(ARG(0) + 7), 0x08A9D718u, 5, 0x089A4AE4u); }
SFA_FUNC(089A648C, step_089A648C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A9E724u, 5, 0x089A64B4u); }
SFA_FUNC(089A674C, step_089A674C) { run_step(c, *B(ARG(0) + 7), 0x08A9E758u, 5, 0x089A6774u); }
SFA_FUNC(089A6CC4, step_089A6CC4) { run_step(c, *B(ARG(0) + 7), 0x08A9E7B4u, 5, 0x089A6CECu); }
SFA_FUNC(089A70F8, step_089A70F8) { run_step(c, *B(ARG(0) + 7), 0x08A9E7FCu, 5, 0x089A7120u); }
SFA_FUNC(089A7AB8, step_089A7AB8) { run_step(c, *B(ARG(0) + 7), 0x08A9E87Cu, 5, 0x089A7AE0u); }
SFA_FUNC(089A8ADC, step_089A8ADC) { run_step_with(c, (uint32_t)S8(ARG(0) + 73), 0x08A9E970u, *W(ARG(0) + 88), 0x089A8B08u); }
SFA_FUNC(089A8B14, step_089A8B14) { run_step(c, *B(ARG(0) + 4), 0x08A9E980u, 6, 0x089A8B3Cu); }
SFA_FUNC(089A8C04, step_089A8C04) { run_step(c, *B(ARG(0) + 4), 0x08A9E990u, 6, 0x089A8C2Cu); }
SFA_FUNC(089AFF04, step_089AFF04) { run_step(c, *B(ARG(0) + 6), 0x08AA3B90u, 5, 0x089AFF2Cu); }
SFA_FUNC(089B04E4, step_089B04E4) { run_step(c, (uint32_t)S8(ARG(0) + 192), 0x08AA3BE0u, 5, 0x089B050Cu); }
SFA_FUNC(089B11DC, step_089B11DC) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08AA3C1Cu, 5, 0x089B1204u); }
SFA_FUNC(089B1210, step_089B1210) { run_step(c, *B(ARG(0) + 7), 0x08AA3C4Cu, 5, 0x089B1238u); }
SFA_FUNC(089B1DB0, step_089B1DB0) { run_step(c, *B(ARG(0) + 7), 0x08AA3CF0u, 5, 0x089B1DD8u); }
SFA_FUNC(089B21E0, step_089B21E0) { run_step(c, *B(ARG(0) + 7), 0x08AA3D10u, 5, 0x089B2208u); }
SFA_FUNC(089B2B04, step_089B2B04) { run_step(c, *B(ARG(0) + 4), 0x08AA3D58u, 5, 0x089B2B2Cu); }
SFA_FUNC(089B2CA4, step_089B2CA4) { run_step(c, *B(ARG(0) + 3), 0x08AA3D7Cu, 5, 0x089B2CCCu); }
SFA_FUNC(089B3498, step_089B3498) { run_step(c, *B(ARG(0) + 4), 0x08AA3DF8u, 5, 0x089B34C0u); }
SFA_FUNC(089B3848, step_089B3848) { run_step(c, *B(ARG(0) + 4), 0x08AA3E2Cu, 5, 0x089B3870u); }
SFA_FUNC(089B39D0, step_089B39D0) { run_step(c, *B(ARG(0) + 4), 0x08AA3E3Cu, 5, 0x089B39F8u); }
SFA_FUNC(089B58B4, step_089B58B4) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08AA7060u, 5, 0x089B58DCu); }
SFA_FUNC(089B5904, step_089B5904) { run_step(c, *B(ARG(0) + 7), 0x08AA708Cu, 5, 0x089B592Cu); }
SFA_FUNC(089B5AF4, step_089B5AF4) { run_step(c, *B(ARG(0) + 7), 0x08AA7098u, 5, 0x089B5B1Cu); }
SFA_FUNC(089B5D8C, step_089B5D8C) { run_step(c, *B(ARG(0) + 7), 0x08AA70A8u, 5, 0x089B5DB4u); }
SFA_FUNC(089B600C, step_089B600C) { run_step(c, *B(ARG(0) + 7), 0x08AA70BCu, 5, 0x089B6034u); }
SFA_FUNC(089B61D0, step_089B61D0) { run_step(c, *B(ARG(0) + 7), 0x08AA70C8u, 5, 0x089B61F8u); }
SFA_FUNC(089B6868, step_089B6868) { run_step(c, *B(ARG(0) + 7), 0x08AA7100u, 5, 0x089B6890u); }
SFA_FUNC(089B9DB8, step_089B9DB8) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08AAA050u, 5, 0x089B9DE0u); }
SFA_FUNC(089B9E08, step_089B9E08) { run_step(c, *B(ARG(0) + 7), 0x08AAA088u, 5, 0x089B9E30u); }
SFA_FUNC(089BA000, step_089BA000) { run_step(c, *B(ARG(0) + 7), 0x08AAA094u, 5, 0x089BA028u); }
SFA_FUNC(089BB7B0, step_089BB7B0) { run_step(c, *B(ARG(0) + 7), 0x08AAA134u, 5, 0x089BB7D8u); }
SFA_FUNC(089BBA24, step_089BBA24) { run_step(c, *B(ARG(0) + 7), 0x08AAA148u, 5, 0x089BBA4Cu); }
SFA_FUNC(089BBCA8, step_089BBCA8) { run_step(c, *B(ARG(0) + 7), 0x08AAA160u, 5, 0x089BBCD0u); }
SFA_FUNC(089BCD70, step_089BCD70) { run_step(c, *B(ARG(0) + 7), 0x08AAA1D4u, 5, 0x089BCD98u); }
SFA_FUNC(089BE8C0, step_089BE8C0) { run_step(c, *B(ARG(0) + 4), 0x08AAA348u, 5, 0x089BE8E8u); }
SFA_FUNC(089BEA00, step_089BEA00) { run_step(c, *B(ARG(0) + 4), 0x08AAA358u, 5, 0x089BEA28u); }
SFA_FUNC(089BF10C, step_089BF10C) { run_step(c, *B(ARG(0) + 3), 0x08AB14D0u, 5, 0x089BF134u); }
SFA_FUNC(089C1284, step_089C1284) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08AB1550u, 5, 0x089C12ACu); }
SFA_FUNC(089C12D4, step_089C12D4) { run_step(c, *B(ARG(0) + 7), 0x08AB1584u, 5, 0x089C12FCu); }
SFA_FUNC(089C1440, step_089C1440) { run_step(c, *B(ARG(0) + 7), 0x08AB15B0u, 5, 0x089C1468u); }
SFA_FUNC(089C1AE4, step_089C1AE4) { run_step(c, *B(ARG(0) + 7), 0x08AB15E0u, 5, 0x089C1B0Cu); }
SFA_FUNC(089C1C34, step_089C1C34) { run_step(c, *B(ARG(0) + 7), 0x08AB15E8u, 5, 0x089C1C5Cu); }
SFA_FUNC(089C1EB8, step_089C1EB8) { run_step(c, *B(ARG(0) + 7), 0x08AB15F8u, 5, 0x089C1EE0u); }
SFA_FUNC(089C215C, step_089C215C) { run_step(c, *B(ARG(0) + 7), 0x08AB1610u, 5, 0x089C2184u); }
SFA_FUNC(089C4184, step_089C4184) { run_step(c, *B(ARG(0) + 4), 0x08AB17C0u, 5, 0x089C41ACu); }
SFA_FUNC(089C4364, step_089C4364) { run_step(c, *B(ARG(0) + 4), 0x08AB17D0u, 5, 0x089C438Cu); }
SFA_FUNC(089C4DC8, step_089C4DC8) { run_step(c, *B(ARG(0) + 3), 0x08AB1828u, 5, 0x089C4DF0u); }
SFA_FUNC(089C59A4, step_089C59A4) { run_step(c, *B(ARG(0) + 7), 0x08AB1898u, 5, 0x089C59CCu); }
SFA_FUNC(089C791C, step_089C791C) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08AB5D38u, 5, 0x089C7944u); }
SFA_FUNC(089C7950, step_089C7950) { run_step(c, *B(ARG(0) + 7), 0x08AB5D74u, 5, 0x089C7978u); }
SFA_FUNC(089C7C98, step_089C7C98) { run_step(c, *B(ARG(0) + 7), 0x08AB5D90u, 5, 0x089C7CC0u); }
SFA_FUNC(089C7F64, step_089C7F64) { run_step(c, *B(ARG(0) + 7), 0x08AB5DA0u, 5, 0x089C7F8Cu); }
SFA_FUNC(089C9328, step_089C9328) { run_step(c, *B(ARG(0) + 7), 0x08AB5E3Cu, 5, 0x089C9350u); }
SFA_FUNC(089CB258, step_089CB258) { run_step(c, *B(ARG(0) + 3), 0x08AB5FCCu, 5, 0x089CB280u); }
SFA_FUNC(089CB838, step_089CB838) { run_step(c, *B(ARG(0) + 3), 0x08AB6020u, 5, 0x089CB860u); }
SFA_FUNC(089CBAE8, step_089CBAE8) { run_step(c, *B(ARG(0) + 5), 0x08AB605Cu, 5, 0x089CBB10u); }
SFA_FUNC(089CC86C, step_089CC86C) { run_step(c, *B(ARG(0) + 3), 0x08AB60F8u, 5, 0x089CC894u); }
SFA_FUNC(089CC950, step_089CC950) { run_step(c, *B(ARG(0) + 4), 0x08AB6124u, 5, 0x089CC978u); }
SFA_FUNC(089CCF08, step_089CCF08) { run_step(c, *B(ARG(0) + 4), 0x08AB6134u, 5, 0x089CCF30u); }


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08880568(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_08970B68(Cpu *c);
void f_08970C08(Cpu *c);

/* (obj): its +7 one up (left in a2), then 0x088616EC on (obj, 0) (0x20 frame). */
static void up_7_then_616ec(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    c->r[31] = back; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), `landed`; otherwise 0x08861848 (0x20 frame). */
static void landed_or_go(Cpu *c, GuestFn landed, uint32_t back_go, uint32_t back_land) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = back_go; f_08861848(c); }
    else { c->r[31] = back_land; landed(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its byte at `step` one up; its owner's (+88) +536 one down, and the owner's +228 cleared
   when it holds the object. Three copies. */
static void obj_done_with_owner(Cpu *c, uint32_t step) {
    gaddr o = ARG(0);
    c->r[5] = o;
    ARG(0) = *W(o + 88);
    c->r[6] = *B(o + step) + 1u;
    *B(o + step) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 536);
    c->r[7] = *W(ARG(0) + 228);
    c->r[6] -= 1;
    *B(ARG(0) + 536) = (uint8_t)c->r[6];
    if (c->r[7] == o) *W(ARG(0) + 228) = 0;
}

/* (obj): landed (+75 below zero), its step one up and +5 cleared; then 0x088D3DD8 (0x20 frame). */
static void landed_next_step_then_d3dd8(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 4);
        *B(ARG(0) + 5) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f_088D3DD8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): its owner's (+92) +543 becomes 5, then
   0x0886469C on the object. */
SFA_FUNC(08943CC0, tail_owner_543_5) {
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 5;
    *B(ARG(0) + 543) = 5;
    ARG(0) = c->r[16];
    f_0886469C(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08977DD8, up_7_then_616ec_c) { up_7_then_616ec(c, 0x08977DF4u); }

SFA_FUNC(08977F98, up_7_then_616ec_d) { up_7_then_616ec(c, 0x08977FB4u); }

SFA_FUNC(08978144, up_7_then_616ec_e) { up_7_then_616ec(c, 0x08978160u); }

/* (fighter): its +7 one up and +696 = 1, then 0x088616EC on (fighter, 5) (0x20 frame). */
SFA_FUNC(0897C714, step_7_up_696_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 696) = 1;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 5;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Ends of routines with the object in s0 (0x20 frame; s1 kept too in the second): 0x088D2E04 twice,
   then its +77 cleared. */
SFA_FUNC(089B5F64, tail_2e04_twice_clear_77) {
    ARG(0) = c->r[16]; ARG(1) = 9;
    f_088D2E04(c);
    ARG(0) = c->r[16]; ARG(1) = 0x13;
    f_088D2E04(c);
    *B(c->r[16] + 77) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08970B68 while its +5 is clear, else 0x08970C08 (0x20 frame). */
SFA_FUNC(08970B2C, by_5) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_08970B68(c); }
    else { f_08970C08(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up and +82 = 30, then 0x08880568 when its +702 is set (0x20 frame). */
SFA_FUNC(0885E518, step_up_82_then_80568) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(0) + 702);
    ARG(2) = 0x1E;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 0x1E;
    if (ARG(1) != 0) { f_08880568(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089778B4, landed_469c_or_go_b) { landed_or_go(c, f_0886469C, 0x089778D4u, 0x089778E8u); }

SFA_FUNC(089C5320, obj_done_with_owner_a) { obj_done_with_owner(c, 5); }

SFA_FUNC(089C57E0, obj_done_with_owner_b) { obj_done_with_owner(c, 5); }

SFA_FUNC(089C5354, landed_next_step_then_d3dd8_a) { landed_next_step_then_d3dd8(c, 0x089C5380u); }

SFA_FUNC(089C5814, landed_next_step_then_d3dd8_b) { landed_next_step_then_d3dd8(c, 0x089C5840u); }



void f_088215C4(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);

/* (fighter): with bit 7 of its +75 (landed), +11 takes +697 and `landed`; otherwise 0x08861848 (0x20
   frame). */
static void landed7_face(Cpu *c, GuestFn landed, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[6] = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[31] = back_land; landed(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; below zero its step becomes 2, otherwise +16 moves by +96. */
SFA_FUNC(0897079C, count_82_move_or_step_2) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    int over = (int32_t)ARG(1) < 0;
    ARG(1) = 2;
    if (over) { *B(ARG(0) + 4) = 2; return; }
    ARG(2) = *W(ARG(0) + 96);
    ARG(1) = *W(ARG(0) + 16) + ARG(2);
    *W(ARG(0) + 16) = ARG(1);
}

/* (fighter): +236 = 4, +7 = 3, +96 = 0x60000, +104 = -0x8000, then 0x088616EC (fighter, 2) (0x20
   frame). */
SFA_FUNC(08977BF8, step_3_dash_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = 4; ARG(2) = 3;
    *B(ARG(0) + 236) = 4;
    *B(ARG(0) + 7) = 3;
    ARG(1) = 0x60000; ARG(2) = 0xFFFF8000u;
    *W(ARG(0) + 96) = 0x60000;
    *W(ARG(0) + 104) = 0xFFFF8000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 2;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): with bit 7 of its +75 (landed), +7 = 2 and 0x088616EC (fighter, 0x1D); otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(0897843C, landed7_step_2_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    int landed = ARG(1) != 0;
    ARG(1) = 2;
    if (landed) {
        *B(ARG(0) + 7) = 2;
        ARG(1) = 0x1D;
        f_088616EC(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0897C69C, landed7_face_469c_b) { landed7_face(c, f_0886469C, 0x0897C6C0u, 0x0897C6D4u); }

SFA_FUNC(0897C744, landed7_face_4740_a) { landed7_face(c, f_08864740, 0x0897C768u, 0x0897C77Cu); }

SFA_FUNC(0897C80C, landed7_face_469c_c) { landed7_face(c, f_0886469C, 0x0897C830u, 0x0897C844u); }

SFA_FUNC(0897C8DC, landed7_face_4740_b) { landed7_face(c, f_08864740, 0x0897C900u, 0x0897C914u); }

/* (fighter): with its +77 set, its +7 one up and +83 = 0x38; then 0x08861848 (0x20 frame). */
SFA_FUNC(08967F5C, step_up_83_if_77_then_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 0x38;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = ARG(0) + 0x52;
        *B(ARG(1) + 1) = 0x38;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; below zero its +5 goes one up; then 0x088215C4 (0x20 frame). */
SFA_FUNC(08970604, count_82_up_5_then_215c4) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
    }
    f_088215C4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+92) +653 = 1, then the handler its +7 picks from the table at 0x08AB5E70
   (0x20 frame). */
SFA_FUNC(089C9964, owner_653_then_step_5e70) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = 1;
    *B(ARG(1) + 653) = 1;
    ARG(2) = 0x08AB5E70u;
    ARG(1) = *W((*B(ARG(0) + 7) << 2) + 0x08AB5E70u);
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08935E6C(Cpu *c);
void f_089376A8(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* As 0x0895AE28. */
SFA_FUNC(089B3170, up_5_speed_c0000_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5) + 1u;
    c->r[5] = 0xC0000;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0xC0000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out(c);
}

/* (obj): 0x088D3DD8, then when +75 is below zero, the next step (+4; +7 and +1 cleared) (0x20 frame). */
SFA_FUNC(089C5274, d3dd8_then_next) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3DD8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 7) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 0;
    }
    frame_s0_out(c);
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up and 0x0886B144 (fighter, 0x20); else
 * 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C9E90, if_77_up_b144_20) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) { f_088D3EC0(c); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    *B(ARG(0) + 77) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x20;
    f_0886B144(c);
    frame_out(c);
}

/* (fighter): 0x089376A8, then 0x08935E6C while its y (+22) is below its floor (+132), else 0x08861848 (0x20 frame). */
SFA_FUNC(08935E1C, f76a8_then_by_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089376A8(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08935E6C(c); }
    else { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 3), then 0x088616EC (fighter, 0) (0x20 frame). */
SFA_FUNC(089777C4, up_262_ca2c_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 3;
    f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[5] = 0; f_088616EC(c);
    frame_s0_out(c);
}

/* (obj): y (+22) = 40; when +75 is below zero, its step one up; then 0x088219B0 and 0x08821424 (0x20 frame). */
SFA_FUNC(089A22EC, y40_step_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = 0x28;
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    *H(ARG(0) + 22) = 0x28;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[6] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out(c);
}



void f_08821368(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D2DDC(Cpu *c);
void f_088D3848(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_08978890(Cpu *c);

static void frame_s0_out_tails444(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): when its owner's (+88) +77 is below zero and the owner is within 0xB0 behind to 0xB0 ahead
 * of it in x (+18), +5 one up. */
static void up_if_owner_near_leaf(Cpu *c) {
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(c->r[5] + 77);
    if ((int32_t)c->r[6] >= 0) return;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[5] - c->r[6] + 0xB0) & 0xFFFF;
    c->r[5] = (int32_t)c->r[5] < 353;
    if (c->r[5] == 0) return;
    c->r[5] = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (fighter): when +75 is below zero, its owner's (+92) +543 = 5 and 0x08864740; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0896CDD0, owner_543_4740_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; f_08864740(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails444(c);
}

/* (fighter): when its +77 is set, step 3, 0x0886B144 (fighter, 0x57) and 0x08861848; else 0x08978890 (0x20 frame). */
SFA_FUNC(0897773C, if_77_step_3_57_or_8890) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08978890(c);
    } else {
        ARG(0) = 3;
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0x57; f_0886B144(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails444(c);
}

/* (fighter): +7 one up, then 0x088616EC (fighter, the half-word for 0x08821368's low three bits in the
 * table at 0x08A925B4) (0x20 frame). */
SFA_FUNC(0897C7BC, up_then_random_25b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    f_08821368(c);
    ARG(0) = c->r[2] & 7;
    c->r[5] = 0x08A925B4u;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16];
    f_088616EC(c);
    frame_s0_out_tails444(c);
}

SFA_FUNC(089B3124, up_if_owner_near_b) { up_if_owner_near_leaf(c); }

/* (fighter): 0x088D3EC0; when its +77 is set, +7 one up, +73 = 1, 0x088D2DDC and 0x088D3848 (0x20 frame). */
SFA_FUNC(089C97B0, d3ec0_if_77_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; f_088D2DDC(c);
        ARG(0) = c->r[16]; f_088D3848(c);
    }
    frame_s0_out_tails444(c);
}

/* (fighter): when its +77 is set, +7 one up, 0x0887DD30 (fighter, 0x54) and 0x0886B144 (fighter, 0x1F);
 * then 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C9CDC, if_77_dd30_b144) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x54;
        f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x1F; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    frame_s0_out_tails444(c);
}



void f_08821368(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3C88(Cpu *c);
void f_0896F62C(Cpu *c);
void f_08978890(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): when +75 is below zero, +5 one up and +0x53 = 0x20; then 0x088219B0 and 0x088215C4 (0x20 frame). */
static void up_53_20_by_75_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 0x20;
        c->r[5] += 1;
        *B(c->r[5]) = 0x20;
    }
    ARG(0) = c->r[16]; c->r[31] = b; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_088215C4(c);
    frame_s0_out_tails445(c);
}

/* (obj): when its kind (+139) is its owner's (+88), the routine for its step (+4) from the table; else
 * 0x088D3C88 (0x20 frame). Three copies. */
static void steps_if_owner_kind(Cpu *c, uint32_t table, uint32_t b_steps, uint32_t b_else) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(ARG(0) + 139);
    c->r[5] = (uint32_t)S8(c->r[5] + 139);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != c->r[6]) { c->r[31] = b_else; f_088D3C88(c); frame_out_tails445(c); return; }
    c->r[6] = table;
    c->r[5] = *W(((uint32_t)*B(ARG(0) + 4) << 2) + table);
    c->r[31] = b_steps; rt_call_indirect(c, c->r[5]);
    frame_out_tails445(c);
}

/* (fighter): 0x0896F62C; while its +100 is below zero, +7 one up and 0x088616EC (fighter, 3); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0896CD10, f62c_up_3_when_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896F62C(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 3;
        f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): when its +77 is set, step 3, 0x0887DD30 (fighter, 0x55) and 0x0886B144 (fighter, 0x53);
 * else 0x08978890 (0x20 frame). */
SFA_FUNC(089772B8, if_77_step_3_dd30_or_8890) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08978890(c);
    } else {
        ARG(0) = 3;
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0x55; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x53; f_0886B144(c);
    }
    frame_s0_out_tails445(c);
}

SFA_FUNC(089B33D0, up_53_20_by_75_b) { up_53_20_by_75_at(c, 0x089B340Cu); }

/* The end of a routine with the fighter in s0 (0x20 frame): for a0 below 5, +7 one up and 0x088D2E04
 * (s0, 9) then (s0, 0x15); for a0 5, +262 cleared; +77 cleared either way. */
SFA_FUNC(089B5F48, tail_by_a0_5) {
    c->r[5] = (int32_t)ARG(0) < 5;
    ARG(0) = (int32_t)ARG(0) < 6;
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 9;
        f_088D2E04(c);
        ARG(0) = c->r[16]; c->r[5] = 0x15; f_088D2E04(c);
    } else if (ARG(0) != 0) {
        *B(c->r[16] + 262) = 0;
    }
    *B(c->r[16] + 77) = 0;
    frame_s0_out_tails445(c);
}

SFA_FUNC(089C4DFC, steps_1834_if_owner_kind) { steps_if_owner_kind(c, 0x08AB1834u, 0x089C4E48u, 0x089C4E20u); }

SFA_FUNC(089C538C, steps_1864_if_owner_kind) { steps_if_owner_kind(c, 0x08AB1864u, 0x089C53D8u, 0x089C53B0u); }

/* (fighter): when 0x08862004 says so, +73 cleared, y (+20) its floor (+132), 0x0887C614 and
 * 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(089CA008, land_c614_if_62004_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): +7 one up, +644 = 3, +262 = 1, +696 and +235 cleared, 0x08837098, then 0x088616EC
 * (fighter, 2) (0x20 frame). */
SFA_FUNC(0896CC54, up_644_3_then_two) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 3;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 644) = 3;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 2; f_088616EC(c);
    frame_s0_out_tails445(c);
}

/* (obj): while its owner (+88) is in use (+0), its x (+18) the owner's and 0x088219B0, 0x088215C4;
 * once it is not, its step one up (0x20 frame). */
SFA_FUNC(08970888, follow_owner_x) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = *B(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        c->r[5] = (uint32_t)S16(ARG(0) + 18);
        ARG(0) = c->r[16];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        f_088219B0(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): +7 one up, +696 = 1, then 0x088616EC (fighter, the half-word for 0x08821368's low three
 * bits in the table at 0x08A925CC) (0x20 frame). */
SFA_FUNC(0897C884, up_696_then_random_25cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 696) = 1;
    f_08821368(c);
    ARG(0) = c->r[2] & 7;
    c->r[5] = 0x08A925CCu;
    ARG(0) = ARG(0) + ARG(0) + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16];
    f_088616EC(c);
    frame_s0_out_tails445(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0887C614(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when it says so, step s, it lands (y +20 its floor +132, +73 cleared),
 * 0x0887C614 and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Four copies. */
static void land_step_16ec_at(Cpu *c, uint32_t s, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = s;
        *B(c->r[16] + 7) = (uint8_t)s;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b3; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132, +20 and +73
 * cleared) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Two copies. */
static void f2004_up_land_16ec_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when 0x0886AE04 (fighter, k) says so, +7 one up and 0x088616EC (fighter, kUp); else +7 = 2
 * and 0x088616EC (fighter, k2) (0x20 frame). */
static void ae04_up_or_step_2_at(Cpu *c, uint32_t k, uint32_t kUp, uint32_t k2, uint32_t b1, uint32_t bUp, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = k; c->r[31] = b1; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = kUp; c->r[31] = bUp; f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = k2; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

SFA_FUNC(0894480C, land_step_7_16ec_7) { land_step_16ec_at(c, 7, 7, 0x08944820u, 0x08944830u, 0x08944854u, 0x08944860u); }

SFA_FUNC(08944D30, land_step_8_16ec_d) { land_step_16ec_at(c, 8, 0xD, 0x08944D44u, 0x08944D54u, 0x08944D78u, 0x08944D84u); }

SFA_FUNC(089769F0, f2004_up_land_16ec_37) { f2004_up_land_16ec_at(c, 0x37, 0x08976A04u, 0x08976A14u, 0x08976A40u); }

/* (fighter): when bit 7 of its +75 is set, +7 one up and 0x088616EC (fighter, 6 when its +236 is 2,
 * else 7); else 0x08861848 (0x20 frame). */
SFA_FUNC(0899BA18, by_75_up_16ec_by_236) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 236);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 2;
    if (ARG(2) == 2) { ARG(1) = 6; }
    else { ARG(1) = 7; }
    f_088616EC(c);
    frame_out_tails446(c);
}

SFA_FUNC(089C9F18, ae04_55_up_or_step_2) { ae04_up_or_step_2_at(c, 0x55, 0x43, 0x3E, 0x089C9F30u, 0x089C9F68u, 0x089C9F48u); }



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_088D3DD8(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails447(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132; +20 and +73
 * cleared) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Three copies. */
static void f2004_up_land_16ec_at_tails447(Cpu *c, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = k; c->r[31] = b2; f_088616EC(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): its count at +83 one down; once it is below zero, +7 one up, +100 = 0, +108 = -0x8000,
 * +74 = 1 and 0x08861848 (0x20 frame). */
SFA_FUNC(08935DC0, count_83_fall) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x53;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 0xFFFF8000u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *W(ARG(0) + 100) = 0;
        ARG(1) = 1;
        *W(ARG(0) + 108) = 0xFFFF8000u;
        *B(ARG(0) + 74) = 1;
        f_08861848(c);
    }
    frame_out_tails447(c);
}

/* (fighter): when bit 7 of its +75 is set, +262 cleared, its owner's (+92) +543 = 5, turned round (+11)
 * and 0x0886469C; else 0x0886DB2C and 0x08861848 (0x20 frame). */
SFA_FUNC(08944D94, by_75_turn_469c_or_db2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 262) = 0;
        c->r[5] = 5;
        *B(ARG(0) + 543) = 5;
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): +7 one up, +644 = 3, +262 = 1, +543 = 8, +696 and +235 cleared, 0x08837098, then 0x088616EC
 * (fighter, 4) (0x20 frame). */
SFA_FUNC(0896CE58, up_644_543_8_7098_16ec_4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 3;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 644) = 3;
    c->r[5] = 8;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 543) = 8;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; c->r[5] = 4; f_088616EC(c);
    frame_s0_out_tails447(c);
}

/* (fighter): +7 one up, +262 = 1, +696 cleared, 0x0886CA2C (fighter, 3 + +194), 0x08837098, then
 * 0x088616EC (fighter, 0xB + +194) (0x20 frame). */
SFA_FUNC(0897C954, up_262_ca2c_7098_16ec_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 3;
    *B(c->r[16] + 696) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0xB) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails447(c);
}

SFA_FUNC(089A701C, f2004_up_land_16ec_7) { f2004_up_land_16ec_at_tails447(c, 7, 0x089A7030u, 0x089A7070u, 0x089A7060u); }

/* (fighter): 0x088D3DD8; when its +77 is set, +7 one up, its speeds +96 and +100 turned round and +141
 * = 30 (0x20 frame). */
SFA_FUNC(089C5010, d3dd8_if_77_bounce) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3DD8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += 1;
        c->r[6] = *W(c->r[16] + 100);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - c->r[6];
        c->r[5] = 0x1E;
        *W(c->r[16] + 100) = ARG(0);
        *B(c->r[16] + 141) = 0x1E;
    }
    frame_s0_out_tails447(c);
}



void f_08821424(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0896F62C(Cpu *c);
void f_08978890(Cpu *c);

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004; once +100 is below zero, step 4, +104 = 0 and +108 the word for its +194 at
 * 0x08A76314; then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0894461C, f2004_falling_step_4_6314) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 4;
        *B(c->r[16] + 7) = 4;
        c->r[5] = 0x08A76314u;
        ARG(0) = *W((ARG(0) << 2) + c->r[5]);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails448(c);
}

/* (fighter): 0x0896F62C; once +100 is below zero, +7 one up, +96 = -0x10000, +104 = 0x1000 and
 * 0x088616EC (fighter, 5); else 0x08861848 (0x20 frame). */
SFA_FUNC(0896CF1C, f62c_falling_16ec_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896F62C(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFF0000u;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x1000;
        *W(c->r[16] + 96) = 0xFFFF0000u;
        *W(c->r[16] + 104) = 0x1000;
        ARG(0) = c->r[16]; c->r[5] = 5; f_088616EC(c);
    }
    frame_s0_out_tails448(c);
}

/* (fighter): 0x08864740 when bit 7 of its +75 is set; else, when its +77 is set, +77 cleared,
 * 0x0886B144 (fighter, 0x56), 0x08861848 and 0x0886DDCC; else 0x08978890 (0x20 frame). */
SFA_FUNC(089776C8, by_75_4740_or_77_b144_56) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08864740(c); frame_s0_out_tails448(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08978890(c); frame_s0_out_tails448(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x56; f_0886B144(c);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails448(c);
}

/* (obj): unless the round's +37 or +78 is set, the handler the table at 0x08AB185C holds for its +5,
 * called; then 0x08821424 (0x20 frame). */
SFA_FUNC(089C52B8, step_5_185c_unless_round) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = 0x08AB185Cu;
            c->r[5] = *W((ARG(0) << 2) + c->r[5]);
            ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
        }
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails448(c);
}



void f_0882196C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0896F62C(Cpu *c);
void f_08971DA8(Cpu *c);

static void frame_s0_out_tails449(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, 0, 0x5C); then 0x08861848 (0x20 frame). */
static void if_77_up_237_fd2c_at(Cpu *c, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = a;
        c->r[6] = b; c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08862004; once +100 is below zero, step 5, +108 = -0x18000 (-0x9000 when +194 is clear)
 * and 0x088616EC (fighter, 0xB); then 0x0886DDCC (0x20 frame). */
SFA_FUNC(08944B50, f2004_falling_step_5_16ec_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    int up = (int32_t)ARG(0) >= 0;
    ARG(0) = 5;
    if (!up) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = 5;
        ARG(0) = c->r[5] != 0 ? 0xFFFE8000u : 0xFFFF7000u;
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0xB; f_088616EC(c);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+96
 * 0x70000, +104 -0x1000, +100 0x40000, +108 -0x7000) (0x20 frame). */
SFA_FUNC(0896CCAC, f61848_if_77_jump_70000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFF000u;
        *W(c->r[16] + 96) = 0x70000;
        *W(c->r[16] + 104) = 0xFFFFF000u;
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFF9000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFF9000u;
    }
    frame_s0_out_tails449(c);
}

/* (fighter): 0x0896F62C; once y (+22) is not past its floor (+132) (compared as half-words), it lands
 * (y the floor, +7 one up, +20 and +73 cleared, +74 = 1) and 0x08861848 (0x20 frame). */
SFA_FUNC(0896CD68, f62c_land_74_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0896F62C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        ARG(0) = 1;
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, in the air (+73 = 1) and its speeds set (+96
 * -0x90000, +104 0x2000, +100 0x40000, +108 -0x7000) (0x20 frame). */
SFA_FUNC(0896CEB8, f61848_if_77_jump_back_90000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = 0xFFF70000u;
        c->r[5] = 0x2000;
        *W(c->r[16] + 96) = 0xFFF70000u;
        *W(c->r[16] + 104) = 0x2000;
        ARG(0) = 0x40000;
        c->r[5] = 0xFFFF9000u;
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFF9000u;
    }
    frame_s0_out_tails449(c);
}

/* (obj): step (+4) one up, 0x08971DA8, +9 = 2, +86 from +78, +164 from its owner (+88), then
 * 0x0882196C (obj, the word at 0x08A8C948) (0x20 frame). */
SFA_FUNC(08970914, next_1da8_picture_c948) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    f_08971DA8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = 2;
    *B(c->r[16] + 9) = 2;
    c->r[5] = *W(c->r[16] + 88);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[5] + 164);
    c->r[5] = 0x08A90000u;
    *W(c->r[16] + 164) = ARG(0);
    ARG(0) = 0x08A8C90Cu;
    c->r[5] = *W(ARG(0) + 60);
    ARG(0) = c->r[16]; f_0882196C(c);
    frame_s0_out_tails449(c);
}

SFA_FUNC(08967C64, if_77_up_fd2c_5c) { if_77_up_237_fd2c_at(c, 0, 0x5C, 0x08967CB4u, 0x08967CBCu); }



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08978890(Cpu *c);
void f_089B298C(Cpu *c);

static void frame_s0_out_tails451(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +77 is set, +77 cleared, +7 one up, +104 = 0, +96 = 0x40000 against its way
 * (+11), 0x08861848 and 0x0886DDCC; else 0x08978890 (0x20 frame). Two copies. */
static void if_77_push_back_40000_at(Cpu *c, uint32_t b_else, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; c->r[31] = b_else; f_08978890(c); frame_s0_out_tails451(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 77) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 104) = 0;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0xFFFC0000u : 0x40000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DDCC(c);
    frame_s0_out_tails451(c);
}

/* (obj): while its owner's (+88) +77 is below zero: at the owner's place (x +18, y +22) with 0x088219B0
 * and 0x088215C4 while the owner is in use (+0), else its step (+4) one up (0x20 frame). */
SFA_FUNC(0897097C, follow_owner_while_77_neg) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0));
        int off = c->r[5] == 0;
        c->r[5] = ARG(0);
        if (off) {
            ARG(0) = *B(c->r[16] + 4) + 1u;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        } else {
            c->r[6] = (uint32_t)S16(c->r[5] + 18);
            ARG(0) = c->r[16];
            *H(c->r[16] + 18) = (uint16_t)c->r[6];
            c->r[5] = (uint32_t)S16(c->r[5] + 22);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            f_088219B0(c);
            ARG(0) = c->r[16]; f_088215C4(c);
        }
    }
    frame_s0_out_tails451(c);
}

SFA_FUNC(08977508, if_77_push_back_40000_c) { if_77_push_back_40000_at(c, 0x08977528u, 0x08977560u, 0x08977568u); }

SFA_FUNC(0897799C, if_77_push_back_40000_d) { if_77_push_back_40000_at(c, 0x089779BCu, 0x089779F4u, 0x089779FCu); }

/* (obj): 0x089B298C, then while it is within 0x1C0 to the left or 0x40 to the right of what 0x08821330
 * answers (x +18), 0x088219B0 and 0x08821424; otherwise its step (+4) one up (0x20 frame). */
SFA_FUNC(089B31B8, f298c_near_or_next) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089B298C(c);
    ARG(0) = c->r[16]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ARG(0) - c->r[5] + 0x40;
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 513;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_08821424(c);
    }
    frame_s0_out_tails451(c);
}



void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);

static void frame_s0_out_tails452(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; then unless its +77 is set, +237 cleared, +7 one up, 0x0886E294 and +573 the
 * byte at 0x08A8B828 for 3 (when +81 is set) or for its +194 (0x20 frame). */
SFA_FUNC(08967CCC, f61848_unless_77_e294_573) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = 0x08A8B828u;
        if (c->r[5] != 0) ARG(0) = (uint32_t)S8(ARG(0) + 3);
        else {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[5] + ARG(0);
            ARG(0) = (uint32_t)S8(ARG(0));
        }
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails452(c);
}



void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_088616EC(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D31EC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089CA064(Cpu *c);

static void frame_s0_out_tails453(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): shown (+1) as its owner (+88) is; unless the byte at 0x092E124D or 0x092E1276 is set, the
 * handler a table holds for its +7, called; then 0x08821424 (0x20 frame). Two copies. */
static void shown_as_owner_step_7_at(Cpu *c, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[6] = *B(ARG(0) + 1);
    c->r[5] = 0x092E0000u;
    ARG(0) = c->r[5] + 0x1228;
    *B(c->r[16] + 1) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = table;
            ARG(0) = (ARG(0) << 2) + c->r[5];
            c->r[5] = *W(ARG(0));
            ARG(0) = c->r[16]; c->r[31] = b1; rt_call_indirect(c, c->r[5]);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08821424(c);
    frame_s0_out_tails453(c);
}

/* (obj): while its owner's (+88) +77 is below zero and the owner is within 0x70 to its left or 0x70 to
 * its right (x +18), +5 one up and 0x088219B0; then 0x088215C4 (0x20 frame). (A copy of 0x0895B014.) */
SFA_FUNC(089B335C, near_owner_up_5_19b0_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(ARG(0) + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = ARG(0) - c->r[5] + 0x70;
        ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < 225;
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 5) + 1u;
            ARG(0) = c->r[16];
            *B(c->r[16] + 5) = (uint8_t)c->r[5];
            f_088219B0(c);
        }
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails453(c);
}

SFA_FUNC(089C4E54, shown_as_owner_step_7) { shown_as_owner_step_7_at(c, 0x08AB1844u, 0x089C4EB0u, 0x089C4EB8u); }

SFA_FUNC(089C5514, shown_as_owner_step_7_b) { shown_as_owner_step_7_at(c, 0x08AB1874u, 0x089C5570u, 0x089C5578u); }

/* (fighter): 0x088D3EC0, 0x088D31EC, 0x089CA064 and 0x088D35D0; when that answers 1, +73 cleared, +7 one
 * up, 0x088D36D0, 0x088D2DBC, 0x088D3960 (fighter, 0, 0) and 0x088616EC (fighter, 0x38 + +194) (0x20
 * frame). */
SFA_FUNC(089C9804, four_calls_land_up_16ec_38) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = c->r[16]; f_088D31EC(c);
    ARG(0) = c->r[16]; f_089CA064(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D36D0(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16];
        c->r[5] += 0x38; f_088616EC(c);
    }
    frame_s0_out_tails453(c);
}



void f_088215C4(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_0896A34C(Cpu *c);

static void frame_out_tails454(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails454(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its count at +83 one down; once below zero its step (+4) one up; else 0x088215C4 when the
 * bytes at 0x08E7594B and 0x08E75952 add up odd (0x20 frame). Two copies. */
static void count_83_next_or_blink_at(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    c->r[7] = c->r[6] << 24;
    *B(c->r[5]) = (uint8_t)c->r[6];
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int done = (int32_t)c->r[5] < 0;
    c->r[5] = 0x08E70000u;
    if (done) {
        c->r[5] = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)c->r[5];
        frame_out_tails454(c);
        return;
    }
    c->r[5] += 0x5910;
    c->r[6] = (uint32_t)S8(c->r[5] + 59);
    c->r[5] = (uint32_t)S8(c->r[5] + 66);
    c->r[5] = (c->r[6] + c->r[5]) & 1;
    if (c->r[5] != 0) { c->r[31] = back; f_088215C4(c); }
    frame_out_tails454(c);
}

/* (fighter): +7 one up when its +123 is set, when bit 238 matches its facing (+11 + 1), or when its
 * +648 is clear and its count at +83 runs out; then 0x0896A34C (0x20 frame). */
SFA_FUNC(08967F9C, up_by_123_238_or_83_a34c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 16) = c->r[31];
    int up = ARG(1) != 0;
    if (!up) {
        ARG(1) = *B(ARG(0) + 11);
        ARG(2) = (uint32_t)S8(ARG(0) + 238);
        ARG(1) += 1;
        ARG(1) = ARG(2) & ARG(1);
        up = ARG(1) != 0;
        if (!up) {
            ARG(1) = (uint32_t)S8(ARG(0) + 648);
            int set = ARG(1) != 0;
            ARG(1) = ARG(0) + 0x52;
            if (set) up = 1;
            else {
                ARG(2) = (uint32_t)S8(ARG(1) + 1) - 1;
                ARG(3) = ARG(2) << 24;
                *B(ARG(1) + 1) = (uint8_t)ARG(2);
                ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
                up = ARG(1) == 0;
            }
        }
    }
    if (up) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_0896A34C(c);
    frame_out_tails454(c);
}

/* (fighter): x (+16) by +96 its way (+11) and +96 by +104 (both cleared once it is below zero); then
 * 0x08864740 when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). */
SFA_FUNC(089680C0, slow_slide_by_75_4740) {
    c->r[29] -= 0x20;
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = *W(ARG(0) + 16);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) {
        *W(ARG(0) + 96) = 0;
        *W(ARG(0) + 104) = 0;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) < 0) { f_08864740(c); }
    else { f_08861848(c); }
    frame_out_tails454(c);
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +696 and +235 cleared
 * and 0x088616EC (fighter, 15); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(089A6628, start_262_254_235_16ec_f_or_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) = 1;
    if (later) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)ARG(1) < 0) { f_0886469C(c); }
        else { f_08861848(c); }
        frame_out_tails454(c);
        return;
    }
    *B(ARG(0) + 262) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 7) = 1;
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    ARG(1) = 0xF; f_088616EC(c);
    frame_out_tails454(c);
}

SFA_FUNC(089B3424, count_83_next_or_blink_b) { count_83_next_or_blink_at(c, 0x089B3474u); }

/* (obj): 0x088D3DD8, x (+16) and y (+20) by +96 and +100, and its count at +141 one down; at zero, +7
 * cleared, step (+4) one up and hidden (+1 cleared) (0x20 frame). */
SFA_FUNC(089C506C, d3dd8_move_count_141) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3DD8(c);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 20);
    ARG(0) += c->r[5];
    c->r[5] = *W(c->r[16] + 100);
    c->r[7] = (uint32_t)S8(c->r[16] + 141);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[6] + c->r[5];
    c->r[5] = c->r[7] - 1;
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int8_t)c->r[5];
    *B(c->r[16] + 141) = (uint8_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 7) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 0;
    }
    frame_s0_out_tails454(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0896A34C(Cpu *c);
void f_08978890(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails455(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): at step 0, +7 and +262 = 1, +254 one down unless its +80 is set, +696 and +235 cleared
 * and 0x088616EC (fighter, 0x2D); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08943BF8, start_262_254_235_16ec_2d_or_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int start = ARG(1) == 0;
    ARG(1) = 1;
    if (!start) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)ARG(1) < 0) { f_0886469C(c); }
        else { f_08861848(c); }
        frame_out_tails455(c);
        return;
    }
    *B(ARG(0) + 7) = 1;
    ARG(2) = 1;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    ARG(1) = 0x2D; f_088616EC(c);
    frame_out_tails455(c);
}

/* (fighter): +123 cleared and +7 one up when its +123 is set, when bit 238 matches its facing (+11 +
 * 1), or when its +648 is clear and its count at +83 runs out; then 0x0896A34C (0x20 frame). */
SFA_FUNC(08967E20, up_clear_123_by_238_or_83_a34c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 123);
    *W(c->r[29] + 16) = c->r[31];
    int up = ARG(1) != 0;
    if (!up) {
        ARG(1) = *B(ARG(0) + 11);
        ARG(2) = (uint32_t)S8(ARG(0) + 238);
        ARG(1) += 1;
        ARG(1) = ARG(2) & ARG(1);
        up = ARG(1) != 0;
        if (!up) {
            ARG(1) = (uint32_t)S8(ARG(0) + 648);
            int set = ARG(1) != 0;
            ARG(1) = ARG(0) + 0x52;
            if (set) up = 1;
            else {
                ARG(2) = (uint32_t)S8(ARG(1) + 1) - 1;
                ARG(3) = ARG(2) << 24;
                *B(ARG(1) + 1) = (uint8_t)ARG(2);
                ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
                up = ARG(1) == 0;
            }
        }
    }
    if (up) {
        ARG(1) = *B(ARG(0) + 7);
        *B(ARG(0) + 123) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
    }
    f_0896A34C(c);
    frame_out_tails455(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132; +73, +20
 * cleared), the byte at 0x092E124B = 0x2D, 0x0886B68C (fighter, 0x5A), 0x088616EC (fighter, 0x1A) and
 * 0x0886DDCC; else 0x08978890 (0x20 frame). */
SFA_FUNC(08977AD4, f2004_land_b68c_16ec_1a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08978890(c); frame_s0_out_tails455(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x092E0000u;
    *H(c->r[16] + 20) = 0;
    ARG(0) = 0x2D;
    c->r[5] += 0x1228;
    *B(c->r[5] + 35) = 0x2D;
    ARG(0) = c->r[16]; c->r[5] = 0x5A; f_0886B68C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1A; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails455(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): at step 0, +7 and +262 = 1, +254 one down unless its +80 is set, +696 and +235 cleared
 * and 0x088616EC (fighter, k); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). Two copies. */
static void start_262_254_235_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = c->r[5] != 0;
    c->r[5] += 1;
    if (later) {
        c->r[5] = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)c->r[5] < 0) { c->r[31] = b[1]; f_0886469C(c); }
        else { c->r[31] = b[2]; f_08861848(c); }
        frame_out_tails456(c);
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
    *B(ARG(0) + 235) = 0;
    c->r[5] = k; c->r[31] = b[0]; f_088616EC(c);
    frame_out_tails456(c);
}

SFA_FUNC(0899B91C, start_262_254_235_16ec_11) {
    static const uint32_t b[3] = { 0x0899B960u, 0x0899B980u, 0x0899B994u };
    start_262_254_235_at(c, 0x11, b);
}



void f_0882196C(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);
void f_089687E8(Cpu *c);
void f_0896F62C(Cpu *c);
void f_08971DA8(Cpu *c);

static void frame_s0_out_tails457(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, k) says so,
 * step 3, +82 = 3 and 0x088616EC (fighter, k3), else +7 one up and 0x088616EC (fighter, 1) (0x20
 * frame). Two copies. */
static void by_75_a6d4_16ec_at(Cpu *c, uint32_t k, uint32_t k3, const uint32_t *b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[31] = b[0]; f_08861848(c); frame_s0_out_tails457(c); return; }
    c->r[5] = k; c->r[31] = b[1]; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 3;
    if (yes) {
        c->r[5] = 3;
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 82) = 3;
        ARG(0) = c->r[16]; c->r[5] = k3; c->r[31] = b[2]; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; c->r[31] = b[3]; f_088616EC(c);
    }
    frame_s0_out_tails457(c);
}

/* (fighter): +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, +20 and +123 cleared, +100, +104, +108
 * cleared, +96 the word for its +194 at 0x08A8B81C, 0x088616EC (fighter, 0x21 + +194) and 0x089687E8
 * (0x20 frame). */
SFA_FUNC(08967BDC, up_three_calls_slide_16ec_21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    *H(c->r[16] + 20) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 123) = 0;
    *W(c->r[16] + 100) = 0;
    c->r[6] = 0x08A8B81Cu;
    *W(c->r[16] + 104) = 0;
    c->r[5] = ARG(0) << 2;
    *W(c->r[16] + 108) = 0;
    c->r[5] += c->r[6];
    c->r[5] = *W(c->r[5]);
    ARG(0) += 0x21;
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    ARG(0) = c->r[16]; f_089687E8(c);
    frame_s0_out_tails457(c);
}

/* (fighter): 0x08861848 unless its +76 is set; then 0x0896F62C, and once y (+22) is not past its floor
 * (+132) (as half-words), it lands there (+20, +73, +262 cleared), +7 one up, +74 = 1 and 0x08861848
 * (0x20 frame). */
SFA_FUNC(0896CF84, unless_76_f62c_land_74) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); }
    ARG(0) = c->r[16]; f_0896F62C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = 1;
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 74) = 1;
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails457(c);
}

/* (obj): step (+4) one up, 0x08971DA8, +9 = 3, y (+22) its owner's (+88), +86 its +78, +164 the
 * owner's, then 0x0882196C (obj, the word at 0x08A8C944) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0897080C, up_1da8_owner_y_196c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08971DA8(c);
    ARG(0) = 3;
    *B(c->r[16] + 9) = 3;
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S16(c->r[17] + 22);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    c->r[5] = 0x08A90000u;
    *W(c->r[16] + 164) = ARG(0);
    ARG(0) = c->r[5] - 0x36F4;
    c->r[5] = *W(ARG(0) + 56);
    ARG(0) = c->r[16]; f_0882196C(c);
    tail_s0_s1(c);
}

SFA_FUNC(08977E00, by_75_a6d4_16ec_1c_or_1) {
    static const uint32_t b[4] = { 0x08977E28u, 0x08977E38u, 0x08977E78u, 0x08977E58u };
    by_75_a6d4_16ec_at(c, 0x24, 0x1C, b);
}

SFA_FUNC(08977FC0, by_75_a6d4_16ec_1b_or_1) {
    static const uint32_t b[4] = { 0x08977FE8u, 0x08977FF8u, 0x08978038u, 0x08978018u };
    by_75_a6d4_16ec_at(c, 0x25, 0x1B, b);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);

static void frame_s0_out_tails458(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x26) says so,
 * step 3, +240 = 0x78, +82 cleared and 0x088616EC (fighter, 0x16), else +7 one up and 0x088616EC
 * (fighter, 1) (0x20 frame). */
SFA_FUNC(0897816C, by_75_a6d4_16ec_16_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { f_08861848(c); frame_s0_out_tails458(c); return; }
    c->r[5] = 0x26; f_0886A6D4(c);
    int yes = c->r[2] != 0;
    ARG(0) = 3;
    if (yes) {
        c->r[5] = 0x78;
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 240) = 0x78;
        *H(c->r[16] + 82) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x16; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; f_088616EC(c);
    }
    frame_s0_out_tails458(c);
}



void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08978890(Cpu *c);

static void tail_s0_s1_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08864740 when bit 7 of its +75 is set; else 0x08978890 until its +77 is set, then +77
 * cleared, 0x0886B144 (fighter, 0x29), 0x08861848, 0x0886DDCC and 0x0886E3CC (10, 0x14) for the fighter
 * and its owner (+92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08977B58, by_75_4740_or_8890_or_b144_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08864740(c); tail_s0_s1_tails460(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08978890(c); tail_s0_s1_tails460(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x29; f_0886B144(c);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x14; f_0886E3CC(c);
    tail_s0_s1_tails460(c);
}



void f_0886B144(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails461(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0 until its +77 is set; then +7 one up, its speeds set (+96 0x36000, negated when
 * its +11 is set; +100 0x40000, +104 0, +108 -0x6000), 0x0886B144 (fighter, 0x55) and 0x0887DD30
 * (fighter, 0x56) (s0 kept, 0x20 frame). */
SFA_FUNC(089C9F78, by_77_leap_b144_55_dd30_56) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_088D3EC0(c); frame_s0_out_tails461(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x30000;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x36000;
    *W(c->r[16] + 96) = 0x36000;
    ARG(0) = 0x40000;
    *W(c->r[16] + 100) = 0x40000;
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0xFFFFA000u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0xFFFFA000u;
    if (c->r[5] != 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[5] = 0x55; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[5] = 0x56; f_0887DD30(c);
    frame_s0_out_tails461(c);
}



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0892926C(Cpu *c);

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its count at +82 one down; once it runs below zero +4 = 2; until then x (+16) by +96, and +5 one
 * up once it is more than 0x1E0 from 0x08821330's answer (x +18), else 0x088219B0 and 0x088215C4 (s0
 * kept, 0x20 frame). */
SFA_FUNC(08970700, count_82_slide_by_1330) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    int out = (int32_t)ARG(0) < 0;
    ARG(0) = 2;
    if (out) { *B(c->r[16] + 4) = 2; frame_s0_out_tails463(c); return; }
    c->r[5] = *W(c->r[16] + 16);
    c->r[6] = *W(c->r[16] + 96);
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *W(c->r[16] + 16) = c->r[5]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) -= c->r[5];
    ARG(0) += 0x60;
    ARG(0) &= 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 577;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        frame_s0_out_tails463(c);
        return;
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails463(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x29) says so,
 * step 3, +240 the half for its +194 at 0x08A902AC, 0x088616EC (fighter, 0x18) and 0x0886DEC8, else +7
 * one up and 0x088616EC (fighter, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(08977810, by_75_a6d4_29_16ec_18_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { f_08861848(c); frame_s0_out_tails463(c); return; }
    c->r[5] = 0x29; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; f_088616EC(c);
        frame_s0_out_tails463(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 3;
    *B(c->r[16] + 7) = 3;
    c->r[5] = 0x08A902ACu;
    ARG(0) += ARG(0);
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16];
    *H(c->r[16] + 240) = (uint16_t)c->r[5];
    c->r[5] = 0x18; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DEC8(c);
    frame_s0_out_tails463(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else 0x08861848 until its +77 is set, then +77
 * cleared, 0x0887DD30 (fighter, 0x59), 0x0886B144 (fighter, 0x26), step 6, 0x08861848 and 0x0886E3CC
 * (9, 8) for it and its owner (+92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08978390, by_75_469c_or_77_dd30_b144_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_0886469C(c); tail_s0_s1_tails463(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails463(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x59; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x26; f_0886B144(c);
    ARG(0) = 6;
    *B(c->r[16] + 7) = 6;
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
    tail_s0_s1_tails463(c);
}

/* (obj): unless the bytes at 0x092E124D or 0x092E1276 are set: at its first step (+6) step 1,
 * 0x0892926C, +82 = 2 and 0x088768F0; later its count at +82 one down and at zero +0 = 1 and steps 1,
 * 0, 0, 0; then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(089287FC, start_926c_count_82_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 6);
            int later = ARG(0) != 0;
            ARG(0) = 1;
            if (!later) {
                *B(c->r[16] + 6) = 1;
                ARG(0) = c->r[16]; f_0892926C(c);
                ARG(0) = 2;
                *H(c->r[16] + 82) = 2;
                ARG(0) = c->r[16]; f_088768F0(c);
            } else {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                c->r[5] = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
                int run = ARG(0) != 0;
                ARG(0) = 1;
                if (!run) {
                    *B(c->r[16]) = 1;
                    *B(c->r[16] + 4) = 1;
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 0;
                    *B(c->r[16] + 7) = 0;
                }
            }
        }
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails463(c);
}

/* (fighter): 0x08861848; then when its +77 is 3, step 4, in the air (+73 = 1), +104 and +77 cleared and
 * its speeds set (+96 0x24000 its way, +11; +100 0x90000 + +194 << 16, +108 -0x8000 - +194 << 10); then
 * 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08944AB8, f1848_if_77_3_leap_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 3;
    int three = ARG(0) == c->r[5];
    ARG(0) = 4;
    if (three) {
        c->r[5] = 1;
        *B(c->r[16] + 7) = 4;
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 104) = 0;
        *B(c->r[16] + 77) = 0;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x24000u : 0xFFFDC000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[5] << 16;
        c->r[6] = 0x90000;
        ARG(0) += c->r[6];
        c->r[5] <<= 10;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 0xFFFF8000u;
        ARG(0) -= c->r[5];
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails463(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08978890(Cpu *c);

static void frame_s0_out_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails464(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) by +96; 0x08978890 until its +77 is set, then +7 one up, +74 = 0x16, +77 cleared,
 * in the air (+73 = 1), its speeds set (+96 0x50000, -0x50000 when its +11 is set; +100 0xA8000, +108
 * -0x8000), 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08977578, slide_8890_or_leap_a8000) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == 0) { ARG(0) = c->r[16]; f_08978890(c); frame_s0_out_tails464(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x16;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 74) = 0x16;
    ARG(0) = 1;
    *B(c->r[16] + 77) = 0;
    *B(c->r[16] + 73) = 1;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0xFFFB0000u : 0x50000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0xA8000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0xA8000;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails464(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, +73 cleared, it stands on its floor (+132), the
 * byte at 0x092E124B = 0x1E, 0x0886E3CC (10, 0x14) for it and its owner (+92), 0x0887DD30 (fighter,
 * 0x36), 0x088616EC (fighter, 0x46) and 0x0886DDCC; otherwise 0x08978890 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08977618, f2004_land_e3cc_dd30_36_16ec_46) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08978890(c); tail_s0_s1_tails464(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x092E0000u;
    *H(c->r[16] + 20) = 0;
    ARG(0) = 0x1E;
    c->r[5] += 0x1228;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x14; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x36; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x46; f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails464(c);
}

/* (fighter): 0x08864740 when bit 7 of its +75 is set; else 0x08861848 until its +77 is set, then +77
 * cleared, 0x0887DD30 (fighter, 0x32), 0x0886B144 (fighter, 0x25), the byte at 0x092E124B = 0x1E,
 * 0x08861848 and 0x0886E3CC (10, 0xF) for it and its owner (+92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08978048, by_75_4740_or_77_dd30_b144_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08864740(c); tail_s0_s1_tails464(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails464(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x32; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x25; f_0886B144(c);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x1E;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0xF; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0xF; f_0886E3CC(c);
    tail_s0_s1_tails464(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A14(Cpu *c);
void f_08864740(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0887E560(Cpu *c);
void f_08978890(Cpu *c);

static void frame_s0_out_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails466(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; at +77 = 1, +77 cleared, 0x0886B68C (fighter, +194 + 0x52), the round's byte at
 * 0x092E124B = 0x3C, 0x0887E560 and 0x0886E3CC (fighter, 8, 0x10) and (its opponent (+92), 8, 0x10); at
 * +77 = 2, +7 = 3, +77 cleared and x (+18) 0x3C back from the way it faces (+11); then 0x0886DDCC (s0
 * kept, 0x20 frame). */
SFA_FUNC(089449F8, after_1848_by_77_1_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) != 0) {
        int one = ARG(0) == c->r[5];
        c->r[5] = 2;
        if (one) {
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) = c->r[16];
            c->r[5] += 0x52; f_0886B68C(c);
            c->r[5] = 0x092E1228u;
            *B(c->r[16] + 77) = 0;
            ARG(0) = 0x3C;
            *B(c->r[5] + 35) = 0x3C;
            ARG(0) = c->r[16]; f_0887E560(c);
            ARG(0) = c->r[16];
            c->r[5] = 8;
            c->r[6] = 0x10; f_0886E3CC(c);
            ARG(0) = *W(c->r[16] + 92);
            c->r[5] = 8;
            c->r[6] = 0x10; f_0886E3CC(c);
        } else {
            int two = ARG(0) == c->r[5];
            ARG(0) = 3;
            if (two) {
                *B(c->r[16] + 7) = 3;
                *B(c->r[16] + 77) = 0;
                c->r[5] = *B(c->r[16] + 11);
                ARG(0) = c->r[5] != 0 ? 0xFFFFFFC4u : 0x3Cu;
                c->r[5] = (uint32_t)S16(c->r[16] + 18);
                ARG(0) = c->r[5] - ARG(0);
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails466(c);
}

/* (fighter): 0x08861848; then once bit 7 of its +75 is set, at +194 = 2 +123 cleared, +7 one up, +96 =
 * 0xA0000, +104 = -0xB000 and 0x088616EC (fighter, 0x27), else 0x08864740 (s0 kept, 0x20 frame). The
 * original's +77 test can never pass, so its x nudge never runs. */
SFA_FUNC(08968010, after_1848_by_75_194_16ec_27) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 2;
    c->r[5] = c->r[5] < 1u;
    if (c->r[5] == ARG(0)) {
        c->r[6] = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] += c->r[6] != 0 ? 0x10u : 0xFFFFFFF0u;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] == ARG(0)) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 123) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 96) = 0xA0000;
            ARG(0) = 0xFFFF5000u;
            *W(c->r[16] + 104) = 0xFFFF5000u;
            ARG(0) = c->r[16];
            c->r[5] = 0x27; f_088616EC(c);
        } else {
            ARG(0) = c->r[16]; f_08864740(c);
        }
    }
    frame_s0_out_tails466(c);
}

/* (fighter): 0x08861848; while its +77 is clear 0x0886DDCC; then +7 one up, 0x0887DD30 (fighter, 0x55),
 * its opponent (+92) put 0x60 ahead of it (+18, +22), 0x08861A14 (fighter, 3, 2) and 0x0886E3CC
 * (fighter, 9, 8) and (opponent, 9, 8) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08977310, after_1848_by_77_hold_dd30_55) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_0886DDCC(c); tail_s0_s1_tails466(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x55; f_0887DD30(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[17] + 22) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    *H(c->r[17] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[17] + 18);
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = c->r[6] != 0 ? 0x60u : 0xFFFFFFA0u;
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 3;
    c->r[6] = 2; f_08861A14(c);
    ARG(0) = c->r[16];
    c->r[5] = 9;
    c->r[6] = 8; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 9;
    c->r[6] = 8; f_0886E3CC(c);
    tail_s0_s1_tails466(c);
}

/* (fighter): 0x08864740 once bit 7 of its +75 is set; else with +77 clear 0x08978890; with +77 positive
 * +77 cleared, 0x0886B144 (fighter, 0x24) and 0x08861848; with bit 7 of +77 set +77 cleared, the round's
 * byte at 0x092E124B = 0x1E, 0x0887DD30 (fighter, 0x34) and 0x0886E3CC (fighter, 0xA, 0x14) and (its
 * opponent (+92), 0xA, 0x14) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08977E88, by_75_77_4740_8890_b144_dd30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08864740(c); tail_s0_s1_tails466(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) &= 0x80;
    if (!set) { ARG(0) = c->r[16]; f_08978890(c); tail_s0_s1_tails466(c); return; }
    c->r[5] = 0x092E0000u;
    if (ARG(0) == 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x24; f_0886B144(c);
        ARG(0) = c->r[16]; f_08861848(c);
        tail_s0_s1_tails466(c);
        return;
    }
    *B(c->r[16] + 77) = 0;
    ARG(0) = 0x1E;
    c->r[5] = 0x092E1228u;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16];
    c->r[5] = 0x34; f_0887DD30(c);
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0x14; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0x14; f_0886E3CC(c);
    tail_s0_s1_tails466(c);
}



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; at +77 = 1, +7 = 7, in the air (+73 = 1), +77 cleared, its opponent's (+92)
 * +698 = 1, 0x0886B144 (fighter, 0x50) and its speeds by +194 (+96 0x40000 + +194 << 14, the other way
 * facing left, +100 0x70000 + +194 << 16, +104 0, +108 -0x8000 - +194 << 10); then 0x0886DDCC (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08944C74, after_1848_by_77_leap_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        ARG(0) = 1;
        int one = c->r[5] == ARG(0);
        c->r[5] = 7;
        if (one) {
            *B(c->r[16] + 7) = 7;
            *B(c->r[16] + 73) = 1;
            c->r[5] = *W(c->r[16] + 92);
            *B(c->r[16] + 77) = 0;
            *B(c->r[5] + 698) = 1;
            ARG(0) = c->r[16];
            c->r[5] = 0x50; f_0886B144(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[6] = ARG(0) << 14;
            c->r[5] = c->r[6] + 0x40000;
            c->r[7] = ARG(0) << 16;
            *W(c->r[16] + 96) = c->r[5];
            c->r[6] = c->r[7];
            c->r[5] = c->r[6] + 0x70000;
            ARG(0) <<= 10;
            *W(c->r[16] + 100) = c->r[5];
            c->r[5] = 0xFFFF8000u;
            *W(c->r[16] + 104) = 0;
            ARG(0) = c->r[5] - ARG(0);
            c->r[5] = *B(c->r[16] + 11);
            *W(c->r[16] + 108) = ARG(0);
            if (c->r[5] == 0) {
                ARG(0) = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 96) = ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails467(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0896A34C(Cpu *c);

static void frame_s0_out_tails468(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; at +77 = 1 0x0896A34C; at +77 = 2 +77 cleared and x (+18) 0x10 its way; then once
 * bit 7 of +75 is set +7 one up, +123 cleared, +96 the word for +194 at 0x08A8B830 and 0x088616EC
 * (fighter, +194 + 0x24); until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08967E98, after_1848_by_77_a34c_nudge_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; f_0896A34C(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 2;
    if (ARG(0) == c->r[5]) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 77) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0x10u : 0xFFFFFFF0u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails468(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[6] = 0x08A8B830u;
    ARG(0) = c->r[5] << 2;
    *B(c->r[16] + 123) = 0;
    ARG(0) += c->r[6];
    ARG(0) = *W(ARG(0));
    c->r[5] += 0x24;
    *W(c->r[16] + 96) = ARG(0);
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails468(c);
}



void f_08821330(Cpu *c);
void f_0882196C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08978890(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the object (a0) one step on (+4) with +9 = 2 and its owner's (+88) +14, +24, +12, +13 and
 * +11, x the owner's 0x08821330 object's +18 plus the set or clear amount by +11, y the owner's +22,
 * +337 (+86) and +164; then 0x0882196C (obj, the word) (s0, s1 kept, 0x20 frame). */
static void place_by_owner_1330_at(Cpu *c, uint32_t dx_set, uint32_t dx_clear, uint32_t word,
                                   const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 2;
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    ARG(0) = c->r[17];
    c->r[5] = *B(c->r[17] + 13);
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 13) = (uint8_t)c->r[5];
    c->r[31] = b[0]; f_08821330(c);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18) + (c->r[5] != 0 ? dx_set : dx_clear);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *H(c->r[16] + 22) = *H(c->r[17] + 22);
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[17] + 337);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    c->r[5] = *W(word);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0882196C(c);
    tail_s0_s1_tails469(c);
}

/* (fighter): x (+16) by +96; with its +77 clear 0x08978890; else +7 one up, +77 cleared, in the air (+73
 * = 1), +108 = -0x8000, +74 the byte for +194 at 0x08A902B2, +96 and +100 the pair for +194 at
 * 0x08A902B8 (+96 turned round facing right), 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08977A0C, slide_by_77_leap_02b8) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == 0) { ARG(0) = c->r[16]; f_08978890(c); frame_s0_out_tails469(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    *B(c->r[16] + 73) = 1;
    ARG(0) = 0xFFFF8000u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 108) = 0xFFFF8000u;
    ARG(0) = 0x08A902B2u;
    ARG(0) = (uint32_t)S8(c->r[5] + ARG(0));
    c->r[5] <<= 1;
    *B(c->r[16] + 74) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 2;
    c->r[5] = 0x08A902B8u;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = c->r[5];
    ARG(0) = *W(ARG(0) + 4);
    *W(c->r[16] + 100) = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails469(c);
}

/* (obj): placed by its owner 0xC8 ahead (0xB8 facing left) with the word +8 of 0x08AA2F24. */
SFA_FUNC(089B3028, place_by_owner_c8_b8_2f24) {
    static const uint32_t b[2] = { 0x089B307Cu, 0x089B30DCu };
    place_by_owner_1330_at(c, 0xC8, 0xB8, 0x08AA2F24u + 8, b);
}

/* (obj): placed by its owner 0x80 ahead (0x100 facing left) with the word +12 of 0x08AA2F24. */
SFA_FUNC(089B3260, place_by_owner_80_100_2f24) {
    static const uint32_t b[2] = { 0x089B32B4u, 0x089B3314u };
    place_by_owner_1330_at(c, 0x80, 0x100, 0x08AA2F24u + 12, b);
}



void f_08821368(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_088D2C8C(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): with its opponent (+92) at step +117 = 0xD and its +112 not negative the opponent's +568 =
 * 1; then with no pause (+13 and +14 of 0x092E1228 clear) +591 = 1 and a new object 0x08822EAC (0x16, 0)
 * it owns and holds (+88 both ways) with +73 and +72 = 1, look +338, its +12, +13, +14, +24, +38 and
 * +15, and y the floor +132 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089788D8, spawn_16_on_opp_step_d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = *B(ARG(0) + 117);
    c->r[5] = 0xD;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[6] != c->r[5]) { tail_s0_s1_tails470(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 112);
    c->r[17] = 1;
    if ((int32_t)c->r[5] < 0) { tail_s0_s1_tails470(c); return; }
    *B(ARG(0) + 568) = 1;
    c->r[5] = (uint32_t)S8(0x092E1228u + 14);
    ARG(0) = c->r[5] | (uint32_t)S8(0x092E1228u + 13);
    if (ARG(0) != 0) { tail_s0_s1_tails470(c); return; }
    *B(c->r[16] + 591) = 1;
    ARG(0) = 0x16;
    c->r[5] = 0; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { tail_s0_s1_tails470(c); return; }
    *B(ARG(0) + 73) = 1;
    *B(ARG(0) + 3) = *B(c->r[16] + 338);
    *W(ARG(0) + 88) = c->r[16];
    *B(ARG(0) + 12) = *B(c->r[16] + 12);
    *B(ARG(0) + 13) = *B(c->r[16] + 13);
    *B(ARG(0) + 14) = *B(c->r[16] + 14);
    *B(ARG(0) + 72) = 1;
    *H(ARG(0) + 24) = *H(c->r[16] + 24);
    *H(ARG(0) + 38) = *H(c->r[16] + 38);
    *B(ARG(0) + 15) = *B(c->r[16] + 15);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *W(c->r[16] + 88) = ARG(0);
    tail_s0_s1_tails470(c);
}

/* (fighter): with the count +824 clear, 0x088D3EC0 and at +77 = 1 +824 one up and the pose 0x088D2C8C
 * picked by (0x08821368 + the round's +2) mod 3 from {0, 1, 2} on the stack, its result in +820; with
 * +824 set +820 counts down and at zero +7 one up and 0x0886163C (fighter, 0x30), else 0x088D3EC0 (s0,
 * s1 kept, 0x30 frame). */
SFA_FUNC(089BF19C, pose_by_chance_820) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = 0;
    *W(c->r[29] + 20) = 1;
    c->r[5] = 2;
    c->r[6] = *W(ARG(0) + 824);
    *W(c->r[29] + 24) = 2;
    *W(c->r[29] + 28) = c->r[16];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = *W(c->r[16] + 820) - 1;
        *W(c->r[16] + 820) = ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; f_088D3EC0(c);
        } else {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x30; f_0886163C(c);
        }
    } else {
        ARG(0) = c->r[16]; f_088D3EC0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == c->r[17]) {
            ARG(0) = *W(c->r[16] + 824) + 1;
            *W(c->r[16] + 824) = ARG(0);
            f_08821368(c);
            ARG(0) = c->r[2] + (uint32_t)S16(0x092E1228u + 2);
            c->r[5] = 3;
            DIV(c, ARG(0), c->r[5]);
            ARG(0) = c->r[16];
            c->r[5] = *W(c->r[29] + (c->hi << 2) + 16); f_088D2C8C(c);
            ARG(0) = (uint32_t)(int32_t)(int16_t)c->r[2];
            *W(c->r[16] + 820) = ARG(0);
        }
    }
    c->r[16] = *W(c->r[29] + 28);
    c->r[17] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): 0x08861848; +282 and +270 = 1 while its +296 entry is 0xC (else cleared); with bit 7 of
 * +75 set 0x0886469C; else a set +76 (cleared) nudges x by it (turned with facing, and back again in the
 * air at +78 = 1), and x moves by +96 while +77 is clear (s0 kept, 0x20 frame). */
SFA_FUNC(089C9A50, nudge_x_by_76) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = *B(*W(c->r[16] + 296));
    c->r[5] = 0xC;
    int on = ARG(0) == c->r[5];
    ARG(0) = 1;
    *B(c->r[16] + 282) = on ? 1 : 0;
    *B(c->r[16] + 270) = on ? 1 : 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails470(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    if (c->r[5] != 0) {
        c->r[6] = *B(c->r[16] + 11);
        *B(c->r[16] + 76) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[6] != 0) c->r[5] = (uint32_t)(int32_t)(int16_t)(0 - c->r[5]);
        c->r[6] = (uint32_t)S8(c->r[16] + 78);
        c->r[7] = 1;
        ARG(0) = c->r[6] != c->r[7] ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 16) + *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 96);
        *W(c->r[16] + 16) = ARG(0);
    }
    frame_s0_out_tails470(c);
}



void f_08822D2C(Cpu *c);
void f_08861848(Cpu *c);

static void frame_s0_out_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +77 set +7 one up and a new object 0x08822D2C (fighter, 5, 0) it owns (+88) with its
 * +122, +121, +255 = 5, +346 the side and +347 cleared, +14, +337 (+86), +164, +11, +38, position and +112
 * cleared; then +0x53 the side's byte at 0x08A8B82C; and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08967D40, spawn_5_count_b82c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 5;
        c->r[6] = 0; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 122) = *B(c->r[16] + 122);
            c->r[6] = 5;
            *B(ARG(0) + 121) = *B(c->r[16] + 121);
            *B(ARG(0) + 255) = 5;
            *B(ARG(0) + 346) = *B(c->r[16] + 194);
            *B(ARG(0) + 347) = 0;
            *B(ARG(0) + 14) = *B(c->r[16] + 14);
            *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
            *W(ARG(0) + 164) = *W(c->r[16] + 164);
            *B(ARG(0) + 11) = *B(c->r[16] + 11);
            *H(ARG(0) + 38) = *H(c->r[16] + 38);
            *H(ARG(0) + 18) = *H(c->r[16] + 18);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            *H(ARG(0) + 112) = 0;
            *H(ARG(0) + 22) = (uint16_t)c->r[5];
            *W(ARG(0) + 88) = c->r[16];
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A8B82Cu;
        ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5] + 1) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails471(c);
}



void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Two copies: the object (a0): one step on (+4) with +9 = 1 and its owner's (+88) +14, +24, floor +132, +12, +13 and +11, at
 * its x dx ahead and 0x57 below, speed (vx, 0) with up 0x10000 and -0x4000 pull, +337 (+86) and
 * +164; then 0x0882196C (obj, the word) and 0x08821424 (s0 kept, 0x20 frame). */
static void place_by_owner_46_57_at(Cpu *c, uint32_t dx, uint32_t vx, uint32_t word, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 1;
    *B(c->r[16] + 14) = *B(c->r[5] + 14);
    *H(c->r[16] + 24) = *H(c->r[5] + 24);
    *H(c->r[16] + 132) = *H(c->r[5] + 132);
    *B(c->r[16] + 12) = *B(c->r[5] + 12);
    *B(c->r[16] + 13) = *B(c->r[5] + 13);
    *B(c->r[16] + 11) = *B(c->r[5] + 11);
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[5] + 18);
    *H(c->r[16] + 18) = (uint16_t)(c->r[6] != 0 ? ARG(0) + dx : ARG(0) - dx);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[5] + 22) + 0x57);
    *W(c->r[16] + 96) = vx;
    *W(c->r[16] + 104) = 0;
    c->r[6] = 0xFFFFC000u;
    *W(c->r[16] + 100) = 0x10000;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[5] + 337);
    ARG(0) = *W(c->r[5] + 164);
    *W(c->r[16] + 164) = ARG(0);
    c->r[5] = *W(word);
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821424(c);
    frame_s0_out_tails472(c);
}

/* (obj): placed by its owner with the word at 0x08AA2F24. */
SFA_FUNC(089B2D0C, place_by_owner_46_57_2f24) {
    static const uint32_t b[2] = { 0x089B2DD8u, 0x089B2DE0u };
    place_by_owner_46_57_at(c, 0x46, 0x10000, 0x08AA2F24u, b);
}

/* (obj): placed by its owner 0x46 behind, moving back (-0x10000), with the word +4 of 0x08AA2F24. */
SFA_FUNC(089B2F08, place_by_owner_46_57_back_2f24) {
    static const uint32_t b[2] = { 0x089B2FDCu, 0x089B2FE4u };
    place_by_owner_46_57_at(c, 0xFFFFFFBAu, 0xFFFF0000u, 0x08AA2F24u + 4, b);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);

static void frame_s0_out_tails473(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +75 not negative just 0x08861848; else 0x0886A6D4 with 0x1F (0x20 with +193): when it
 * fails step 3 and 0x3D; otherwise the facing +11 set (towards the 0x08821330 partner past 0xC0 with +373,
 * else from the +362 pad bits) and the next step with 2, or with +193 step 4 with 120 at +240, +828 and
 * +832 clear, and step 0. */
SFA_FUNC(089C9BBC, start_or_hold_1f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        f_08861848(c);
        frame_s0_out_tails473(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x20 : 0x1F;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0x3D;
        f_088616EC(c);
        frame_s0_out_tails473(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 2) ? 0 : 1;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 2;
        f_088616EC(c);
    } else {
        *B(c->r[16] + 7) = 4;
        *H(c->r[16] + 240) = 0x78;
        *W(c->r[16] + 828) = 0;
        *W(c->r[16] + 832) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0;
        f_088616EC(c);
    }
    frame_s0_out_tails473(c);
}



void f_08821368(Cpu *c);
void f_0882196C(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0893BE84(Cpu *c);
void f_08971DA8(Cpu *c);
void f_0897CAD4(Cpu *c);

static void tail_s0_s1_tails474(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): faces +697, +235 set, 0x08863114; with +373 or +386 at -1 0x0893BE84; otherwise the next
 * step at +7 with +0x3BB clear: pad +290 bit 2 is 0x0886CA2C (+194) and step +194 + 0x3A; bit 1 with
 * +752 bit 0x10 and +386 not 1 is step 3 (+0x3B9 0x20, step 0x37); anything else the step after with
 * +0x3BB -1 and step 0x18. */
SFA_FUNC(0893BD60, guard_step_by_pad) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[6] = 0xFFFFFFFFu;
    if (S8(c->r[16] + 373) != 0 || (uint32_t)S8(c->r[16] + 386) == c->r[6]) {
        ARG(0) = c->r[16]; f_0893BE84(c);
        tail_s0_s1_tails474(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = c->r[16] + 0x3B8;
    *B(c->r[5] + 3) = 0;
    ARG(0) = *H(c->r[16] + 290);
    if (ARG(0) & 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; f_0886CA2C(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 0x3A) & 0xFFFF;
        ARG(0) = c->r[16]; f_08861674(c);
    } else if ((ARG(0) & 1) && (*H(c->r[16] + 752) & 0x10) && (uint32_t)S8(c->r[16] + 386) != c->r[17]) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[5] + 1) = 0x20;
        ARG(0) = c->r[16]; c->r[5] = 0x37;
        f_08861674(c);
    } else {
        c->r[7] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[7];
        *B(c->r[5] + 3) = (uint8_t)c->r[6];
        ARG(0) = c->r[16]; c->r[5] = 0x18;
        f_08861674(c);
    }
    tail_s0_s1_tails474(c);
}

/* (object, its +88 the owner): the next step at +4, 0x08971DA8, shown, +82 120, floor +132 40, 40 in
 * front of the owner (the x speed turned when facing left), 0x60 up plus a roll & 63 (its low bits into
 * +83), falling (+108 -0x4000), +86 from +78, +164 from the owner; then 0x0882196C with the entry of
 * 0x08A8C90C at +123 plus a roll & 7 (s0..s2 and ra kept at +16). */
SFA_FUNC(08970A20, spark_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_08971DA8(c);
    *B(c->r[16] + 9) = 1;
    c->r[17] = c->r[16] + 0x52;
    *B(c->r[17]) = 0x78;
    *H(c->r[16] + 132) = 0x28;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[18] + 18);
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 96);
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 40);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 96) = ARG(0);
    } else {
        ARG(0) += 0x28;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    f_08821368(c);
    *H(c->r[16] + 22) = (uint16_t)((c->r[2] & 0x3F) + 0x60);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    *B(c->r[17] + 1) = (uint8_t)((uint32_t)S16(c->r[16] + 22) & 3);
    c->r[5] = (uint32_t)S8(c->r[16] + 123);
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[16] + 78);
    ARG(0) = *W(c->r[18] + 164);
    c->r[17] = c->r[5] & 0xFF;
    *W(c->r[16] + 164) = ARG(0);
    f_08821368(c);
    c->r[5] = *W((((c->r[2] & 7) + c->r[17]) << 2) + 0x08A8C90Cu);
    ARG(0) = c->r[16]; f_0882196C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): at a +77 hit the next step at +7 with 3 at +82 and a 0x08822D2C child of kind 0x24 (0x24)
 * (0x0886E3CC (0xA, 0x14) for the fighter, +255 6, +346 and +112 from +194, +80, +347 clear,
 * 0x0897CAD4, +311 2, +312 8, +260 from 0x08A925EC) linked (+228, +536 on); then 0x08861848 and a +76
 * nudge (cleared) of +18 the facing way. */
SFA_FUNC(0897C9B8, spawn_child_24) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *H(c->r[16] + 82) = 3;
        ARG(0) = c->r[16]; c->r[5] = 0x24; c->r[6] = 0x24;
        f_08822D2C(c);
        c->r[17] = c->r[2];
        if (c->r[17] != 0) {
            ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14;
            f_0886E3CC(c);
            *B(c->r[17] + 346) = (uint8_t)S8(c->r[16] + 194);
            *H(c->r[17] + 112) = (uint16_t)((uint32_t)S8(c->r[16] + 194) + 2);
            *B(c->r[17] + 255) = 6;
            *B(c->r[17] + 80) = (uint8_t)S8(c->r[16] + 80);
            *B(c->r[17] + 347) = 0;
            ARG(0) = c->r[16]; c->r[5] = c->r[17];
            f_0897CAD4(c);
            *W(c->r[16] + 228) = c->r[17];
            *B(c->r[16] + 536) = (uint8_t)(*B(c->r[16] + 536) + 1);
            *B(c->r[17] + 311) = 2;
            *B(c->r[17] + 312) = 8;
            c->r[5] = 0x08A925ECu;
            *B(c->r[17] + 260) = (uint8_t)S8((uint32_t)S8(c->r[16] + 194) + c->r[5]);
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[5] = ARG(0);
        *B(c->r[16] + 76) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + (*B(c->r[16] + 11) != 0 ? c->r[5] : ~c->r[5]));
    }
    tail_s0_s1_tails474(c);
}



void f_08822D2C(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DB2C(Cpu *c);

static void frame_s0_out_tails475(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): step 0 is the next step with +262 and +502 set (+502 clear and 0x0886CA2C (4) without
 * +540), 0x08837098 and step +194 + 4; step 1 0x08861848 and at a +77 hit a 0x08822D2C child of kind
 * 0x16 (0) (+122, +121, +255 2, +346 from +194, +14, +38, +336 1, +338 7, +88, +86, +164) and the next
 * step; step 2 0x0886469C with +75 negative, else a +77 bit 1 clears +262 (0x0886DB2C), and 0x08861848. */
SFA_FUNC(08919780, three_steps_child_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 1;
    if (c->r[5] == 0) {
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 262) = 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 540);
        *B(c->r[16] + 502) = 1;
        if (c->r[5] == 0) {
            *B(c->r[16] + 502) = 0;
            ARG(0) = c->r[16]; c->r[5] = 4;
            f_0886CA2C(c);
        }
        ARG(0) = c->r[16]; f_08837098(c);
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) + 4) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
    } else if (c->r[5] == ARG(0)) {
        ARG(0) = c->r[16]; f_08861848(c);
        if (S8(c->r[16] + 77) != 0) {
            ARG(0) = c->r[16]; c->r[5] = 0x16; c->r[6] = 0;
            f_08822D2C(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                uint32_t o = ARG(0), s = c->r[16];
                *B(o + 122) = (uint8_t)S8(s + 122);
                *B(o + 121) = (uint8_t)S8(s + 121);
                *B(o + 255) = 2;
                *B(o + 346) = (uint8_t)S8(s + 194);
                *B(o + 347) = 0;
                *B(o + 14) = *B(s + 14);
                *B(o + 336) = 1;
                *H(o + 38) = (uint16_t)S16(s + 38);
                *B(o + 337) = 0;
                *B(o + 338) = 7;
                *B(o + 339) = 0;
                *W(o + 88) = s;
                *H(o + 86) = *H(s + 86);
                *W(o + 164) = *W(s + 164);
                c->r[5] = *W(s + 164); c->r[6] = 1;
                ARG(0) = *B(s + 7) + 1;
                *B(s + 7) = (uint8_t)ARG(0);
            }
        }
    } else if (c->r[5] == 2) {
        if (S8(c->r[16] + 75) < 0) {
            ARG(0) = c->r[16]; f_0886469C(c);
        } else {
            if (S8(c->r[16] + 77) & 1) {
                *B(c->r[16] + 262) = 0;
                ARG(0) = c->r[16]; f_0886DB2C(c);
            }
            ARG(0) = c->r[16]; f_08861848(c);
        }
    } else {
        ARG(0) = 2;
    }
    frame_s0_out_tails475(c);
}



void f_08822D2C(Cpu *c);
void f_08861848(Cpu *c);
void f_0893B604(Cpu *c);

/* A 0x08822D2C child of kind 0xE set up by 0x0893B604 (+255/+347 clear, +346 from +78, +112 0, +260
 * 0xC, +311 2, +312 8) with the fighter stopped (+96/+100 0) and linked (+228, +536 on). */
static int spawn_child_e(Cpu *c, uint32_t ra_spawn, uint32_t ra_setup) {
    ARG(0) = c->r[16]; c->r[5] = 0xE; c->r[6] = 0;
    c->r[31] = ra_spawn; f_08822D2C(c);
    c->r[20] = c->r[2];
    ARG(0) = c->r[20];
    if (c->r[20] == 0) return 0;
    c->r[5] = c->r[16];
    c->r[31] = ra_setup; f_0893B604(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    *B(c->r[20] + 255) = 0;
    *B(c->r[20] + 346) = (uint8_t)ARG(0);
    *B(c->r[20] + 347) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 96) = 0;
    *H(c->r[20] + 112) = 0;
    *W(c->r[16] + 228) = c->r[20];
    *B(c->r[16] + 536) = (uint8_t)(*B(c->r[16] + 536) + 1);
    return 1;
}

/* (fighter): at a +77 of 1 a child (and with +251 and +286 at least +662 a second with +280 from +662),
 * then the next step with +77 clear and 2 at +0x53; then 0x08861848 (s0..s4 and ra kept at +16, 0x30
 * frame). */
SFA_FUNC(08935C5C, spawn_children_e) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    for (int k = 0; k < 5; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        c->r[18] = 2;
        if (spawn_child_e(c, 0x08935C98u, 0x08935CB0u)) {
            c->r[19] = 0xC;
            *B(c->r[20] + 260) = 0xC;
            c->r[17] = 8;
            *B(c->r[20] + 311) = 2;
            *B(c->r[20] + 312) = 8;
            if (S8(c->r[16] + 251) != 0
                && !((int32_t)((uint32_t)S16(c->r[16] + 286) & 0xFFFF) < (int32_t)((uint32_t)S16(c->r[16] + 662) & 0xFFFF))
                && spawn_child_e(c, 0x08935D24u, 0x08935D38u)) {
                c->r[5] = (uint32_t)S16(c->r[16] + 662);
                *B(c->r[20] + 280) = (uint8_t)(c->r[5] & 0xFF);
                *B(c->r[20] + 260) = (uint8_t)c->r[19];
                *B(c->r[20] + 311) = (uint8_t)c->r[18];
                *B(c->r[20] + 312) = (uint8_t)c->r[17];
            }
        }
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 77) = 0;
        c->r[5] = c->r[16] + 0x52;
        *B(c->r[5] + 1) = (uint8_t)c->r[18];
    }
    ARG(0) = c->r[16]; f_08861848(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08978890(Cpu *c);

static void tail_s0_s1_tails477(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, +92 the rival): the 0x2B throw: step 0 starts it by 0x0886AE04 (+7 2, -1 up, -0x8000 fall,
 * turned by the +96 speed, action 0x2B) or misses (step on, 0x2C); step 1 lands by 0x08862004
 * (0x0886469C) or goes on (0x08861848); step 2 on a +75 hit and landing pins both (+22 the floor, +73
 * clear, +35 of 0x092E1228 0x1E, 0x0886E3CC (10, 25) on both, 0x0887DD30 0x5A, action 0x1A), else
 * 0x08978890; later a hit 0x08864740, a +77 0x0886B144 (0x2B) with 0x08861848, else 0x08978890 (s0,
 * s1 and ra kept at +16). */
SFA_FUNC(089786B4, throw_2b_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[5] = 0x2B;
        f_0886AE04(c);
        ARG(0) = 2;
        if (c->r[2] == 0) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x2C;
            f_088616EC(c);
        } else {
            *B(c->r[16] + 7) = 2;
            c->r[5] = 0xFFFF0000u;
            *W(c->r[16] + 100) = c->r[5];
            ARG(0) = *W(c->r[16] + 96);
            c->r[6] = 0xFFFF8000u;
            c->r[5] = ARG(0) & c->r[5];
            *W(c->r[16] + 108) = c->r[6];
            if (c->r[5] != 0) {
                ARG(0) = (int32_t)ARG(0) < 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; c->r[5] = 0x2B;
            f_088616EC(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
        }
    } else if (ARG(0) == 1) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_08862004(c);
        ARG(0) = c->r[16];
        if (c->r[2] == 0) { f_08861848(c); }
        else { f_0886469C(c); }
    } else {
        c->r[5] = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        c->r[6] = 2;
        ARG(0) &= 0x80;
        if (c->r[5] == c->r[6]) {
            int pin = 0;
            if (ARG(0) != 0) {
                ARG(0) = c->r[16]; f_08862004(c);
                pin = c->r[2] != 0;
            }
            if (!pin) {
                ARG(0) = c->r[16]; f_08978890(c);
            } else {
                ARG(0) = *B(c->r[16] + 7);
                c->r[5] = (uint32_t)S16(c->r[16] + 132);
                ARG(0) += 1;
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                *H(c->r[16] + 22) = (uint16_t)c->r[5];
                *H(c->r[16] + 20) = 0;
                c->r[5] = 0x092E1228u;
                *B(c->r[16] + 73) = 0;
                ARG(0) = 0x1E;
                *B(c->r[5] + 35) = 0x1E;
                ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x19;
                f_0886E3CC(c);
                ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x19;
                f_0886E3CC(c);
                ARG(0) = c->r[16]; c->r[5] = 0x5A;
                f_0887DD30(c);
                ARG(0) = c->r[16]; c->r[5] = 0x1A;
                f_088616EC(c);
                ARG(0) = c->r[16]; f_0886DDCC(c);
            }
        } else if (ARG(0) != 0) {
            ARG(0) = c->r[16]; f_08864740(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; f_08978890(c);
            } else {
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16]; c->r[5] = 0x2B;
                f_0886B144(c);
                ARG(0) = c->r[16]; f_08861848(c);
                ARG(0) = c->r[16]; f_0886DDCC(c);
            }
        }
    }
    tail_s0_s1_tails477(c);
}

/* (fighter, +92 the rival): the 0x2A throw: step 0 starts it by 0x0886AE04 (+7 2, turned by the +96
 * speed, action 0x2D, 0x0886DEC8) or misses (step on, 0x2C); step 1 lands by 0x08862004 (0x0886469C)
 * or goes on; step 2 on +76 drops (+7 3, -0x8000 fall); step 3 lands pinning both (+22 the floor, +35
 * of 0x092E1228 0x1E, 0x0886E3CC (10, 20) on both, 0x0886B68C 0x35), then 0x08861848 unless +77; later
 * a hit 0x08864740, a +77 0x0886B144 (0x2A) with 0x08861848, else 0x08978890 (s0, s1 and ra kept at
 * +16). */
SFA_FUNC(089784BC, throw_2a_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[5] = 0x2A;
        f_0886AE04(c);
        c->r[5] = 2;
        if (c->r[2] == 0) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x2C;
            f_088616EC(c);
        } else {
            ARG(0) = *W(c->r[16] + 96);
            *B(c->r[16] + 7) = 2;
            c->r[5] = ARG(0) & 0xFFFF0000u;
            ARG(0) = (int32_t)ARG(0) < 0;
            if (c->r[5] != 0) {
                ARG(0) ^= 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; c->r[5] = 0x2D;
            f_088616EC(c);
            ARG(0) = c->r[16]; f_0886DEC8(c);
        }
    } else if (ARG(0) == 1) {
        c->r[5] = 2;
        ARG(0) = c->r[16]; f_08862004(c);
        ARG(0) = c->r[16];
        if (c->r[2] != 0) { f_0886469C(c); }
        else { f_08861848(c); }
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 76);
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0xFFFF8000u;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = ARG(0);
        }
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else if (ARG(0) == 3) {
        c->r[5] = 3;
        ARG(0) = c->r[16]; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *H(c->r[16] + 20) = 0;
            c->r[5] = 0x092E1228u;
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0x1E;
            *B(c->r[5] + 35) = 0x1E;
            ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14;
            f_0886E3CC(c);
            ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x14;
            f_0886E3CC(c);
            ARG(0) = c->r[16]; c->r[5] = 0x35;
            f_0886B68C(c);
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        c->r[5] = 3;
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; f_08864740(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; f_08978890(c);
            } else {
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16]; c->r[5] = 0x2A;
                f_0886B144(c);
                ARG(0) = c->r[16]; f_08861848(c);
            }
        }
    }
    tail_s0_s1_tails477(c);
}



void f_088765C0(Cpu *c);

/* A call made inside a frame of its own: the frame (size bytes, ra kept at ra_at) opened, fn called
 * (returning to back) and the frame closed. */
static void framed_call(Cpu *c, uint32_t size, uint32_t ra_at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + ra_at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + ra_at);
    c->r[29] += size;
}

/* (obj, mask): the count by mask (0x088765C0). */
SFA_FUNC(08900AD8, count_by_mask_b) { framed_call(c, 0x20, 16, f_088765C0, 0x08900AE8u); }



void f_08977DA4(Cpu *c);
void f_08977F50(Cpu *c);
void f_089784BC(Cpu *c);
void f_089786B4(Cpu *c);

/* By the object's state byte (+at, read signed or not into a1): zero runs first, else next (from a
 * 0x20 frame). */
static void by_state(Cpu *c, uint32_t at, int sgn, void (*first)(Cpu *), uint32_t b1,
                     void (*next)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = b1; first(c); }
    else { c->r[31] = b2; next(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08977DA4 while +193 is clear, else 0x08977F50. */
SFA_FUNC(08977D68, by_193_7da4_7f50) { by_state(c, 193, 1, f_08977DA4, 0x08977D98u, f_08977F50, 0x08977D84u); }

/* (fighter): 0x089784BC while +193 is clear, else 0x089786B4. */
SFA_FUNC(08978480, by_193_84bc_86b4) { by_state(c, 193, 1, f_089784BC, 0x089784B0u, f_089786B4, 0x0897849Cu); }



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_0886D440(Cpu *c);

/* A fighter's step that runs 0x0886D440 and 0x088370D8 and then move 0x2B (0x2F with +73). */
static void move_2b_or_2f(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3, int mask) {
    c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 73);
    ARG(0) = c->r[5] != 0 ? 0x2F : 0x2B;
    c->r[5] = mask ? ARG(0) & 0xFFFF : ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b3; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* State 1 (+7), then move 0x2B / 0x2F. */
static void state1_move_2b(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    move_2b_or_2f(c, b1, b2, b3, 1);
}

/* (fighter): state 1, then move 0x2B / 0x2F. */
SFA_FUNC(08943AB4, state1_move_2b_e) { state1_move_2b(c, 0x08943AD4u, 0x08943ADCu, 0x08943AF8u); }

/* (fighter): state 1, then move 0x2B / 0x2F. */
SFA_FUNC(089A64F4, state1_move_2b_g) { state1_move_2b(c, 0x089A6514u, 0x089A651Cu, 0x089A6538u); }



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886D440(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08947BD0(Cpu *c);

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
SFA_FUNC(0896D038, step7_2b_2f_i) { step7_2b_2f(c, 0x0896D058u, 0x0896D060u, 0x0896D088u, 0x0896D078u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(08973C40, step7_2b_2f_j) { step7_2b_2f(c, 0x08973C60u, 0x08973C68u, 0x08973C80u, 0x08973C90u); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0898A9FC, step7_2b_2f_k) { step7_2b_2f(c, 0x0898AA1Cu, 0x0898AA24u, 0x0898AA3Cu, 0x0898AA4Cu); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(0899B74C, step7_2b_2f_l) { step7_2b_2f(c, 0x0899B76Cu, 0x0899B774u, 0x0899B79Cu, 0x0899B78Cu); }

/* (fighter): the state on, then move 0x2B / 0x2F. */
SFA_FUNC(089C9578, step7_2b_2f_s) { step7_2b_2f(c, 0x089C9598u, 0x089C95A0u, 0x089C95B8u, 0x089C95C8u); }

/* (fighter): on 0x08862004 state 5 (+7), y at the floor (+132 << 16), +73 cleared, move 6
 * (0x088616EC) and 0x0886DDCC; else 0x08947BD0. */
SFA_FUNC(08944684, land_move6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 5;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 6; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; f_08947BD0(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_0886D440(Cpu *c);

/* The state (+7) on with fld cleared, 0x0886D440 and 0x088370D8, then move 0x2B, or 0x2F with +73. */
static void step7_clear_2b_2f(Cpu *c, uint32_t fld, uint32_t b1, uint32_t b2, uint32_t b2b, uint32_t b2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + fld) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0886D440(c);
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

/* (fighter): the state on with +696 cleared, then move 0x2B / 0x2F. */
SFA_FUNC(08967A58, step7_696_2b_2f) { step7_clear_2b_2f(c, 696, 0x08967A80u, 0x08967A88u, 0x08967AA0u, 0x08967AB0u); }


void f_088D2E54(Cpu *c);
void f_089B7E18(Cpu *c);

/* (fighter, effect): +235 / +820 set, 0x088D2E54 (fighter, 0x2A), 0x089B7E18 (fighter, effect),
 * then the effect's +112 -1, step 2 (+4) and +5 cleared. */
SFA_FUNC(089B616C, effect_start_2a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = 1;
    *B(c->r[17] + 235) = (uint8_t)ARG(0);
    *W(c->r[17] + 820) = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    ARG(0) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x2A; f_088D2E54(c);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; f_089B7E18(c);
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = 2;
    *H(c->r[16] + 112) = (uint16_t)ARG(0);
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    *B(c->r[16] + 5) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_089A84DC(Cpu *c);

/* (fighter): 0x08862004; once falling the state (+7) on, +100 cleared, the pull from 0x08A9E7E8 by
 * +194 and move 5; then 0x089A84DC. */
SFA_FUNC(089A6E64, fall_pull_move5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08A9E7E8u;
        *W(c->r[16] + 100) = 0;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        *W(c->r[16] + 108) = c->r[5];
        c->r[5] = 5; f_088616EC(c);
    }
    ARG(0) = c->r[16]; f_089A84DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_08947BA8(Cpu *c);
void f_089A8AB4(Cpu *c);
void f_089B29CC(Cpu *c);

/* With +76 set: state 2 (+7), out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by +73
 * (clear / set pairs) and fn; then 0x08861848. */
static void out_by_76(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t dx1, uint32_t lk1,
                      void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2; c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if (c->r[5] != 0) { c->r[5] = dx1; ARG(0) = lk1; }
        else { c->r[5] = dx0; ARG(0) = lk0; }
        c->r[6] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b1; f_088823E0(c);
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +76 state 2, out of play, +82 30, 0x088823E0 (fighter, 0 / -36, 0x55 / 0x53 by
 * +73) and 0x08947BA8; then 0x08861848. */
SFA_FUNC(08943B08, out_by_76_7ba8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2; c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = 0xFFFFFFDCu; c->r[6] = 0x53; f_088823E0(c); }
        else { c->r[5] = 0; c->r[6] = 0x55; f_088823E0(c); }
        ARG(0) = c->r[16]; f_08947BA8(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): out on +76 (-10 / -28, 0x68), then 0x089A8AB4. */
SFA_FUNC(089A6548, out_by_76_8ab4) { out_by_76(c, 0xFFFFFFF6u, 0x68, 0xFFFFFFE4u, 0x68, f_089A8AB4, 0x089A65A0u, 0x089A65A8u, 0x089A65B0u); }

/* (obj): 0x089B29CC; at or below the floor the state (+5) on at the floor with +83 16; moved while
 * +77 is clear; then freed. */
SFA_FUNC(089B2E2C, b29cc_land_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089B29CC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[16] + 0x52;
        c->r[5] = 0x10;
        ARG(0) += 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_088219B0(c); }
    ARG(0) = c->r[16]; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_088823E0(Cpu *c);
void f_0896A324(Cpu *c);
void f_08978DEC(Cpu *c);
void f_0898D198(Cpu *c);
void f_089A84DC(Cpu *c);
void f_089C96C4(Cpu *c);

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

/* As out76_step, with the flag byte at +77. */
static void out77_step(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t b0, uint32_t dx1, uint32_t lk1,
                       uint32_t b1, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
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

SFA_FUNC(08967AC0, out76_a324) { out76_step(c, 1, 0x49, 0x08967B0Cu, 0xFFFFFFFBu, 0x44, 0x08967B24u, f_0896A324, 0x08967B2Cu, 0x08967B34u); }

SFA_FUNC(08973CA0, out76_8dec) { out76_step(c, 0x13, 0x33, 0x08973CECu, 0xFFFFFFFDu, 0x41, 0x08973D04u, f_08978DEC, 0x08973D0Cu, 0x08973D14u); }

SFA_FUNC(0898AA5C, out76_d198) { out76_step(c, 0x13, 0x33, 0x0898AAA8u, 0xFFFFFFFDu, 0x41, 0x0898AAC0u, f_0898D198, 0x0898AAC8u, 0x0898AAD0u); }

/* (obj): with +77 clear the state (+7) on, airborne (+73), the speeds set (x +-1 by facing, y
 * -0x2800, x step from the 0x08A9E7DC table by +194); then 0x089A84DC. */
SFA_FUNC(089A6DEC, launch_by_194) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = 1;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = (uint8_t)ARG(2);
        ARG(1) = 0xFFFFD800u;
        *W(ARG(0) + 104) = 0;
        *W(ARG(0) + 108) = ARG(1);
        ARG(2) = *B(ARG(0) + 11);
        ARG(1) = 0xFFFF0000u;
        if (ARG(2) != 0) ARG(1) = 0x10000;
        ARG(2) = (uint32_t)S8(ARG(0) + 194);
        *W(ARG(0) + 96) = ARG(1);
        ARG(1) = ARG(2) << 2;
        ARG(2) = 0x08A9E7DCu;
        ARG(1) += ARG(2);
        ARG(1) = *W(ARG(1));
        *W(ARG(0) + 100) = ARG(1);
    }
    f_089A84DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089C95D8, out77_96c4) { out77_step(c, 0, 0x40, 0x089C9624u, 0, 0x40, 0x089C963Cu, f_089C96C4, 0x089C9644u, 0x089C964Cu); }



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_088823E0(Cpu *c);
void f_0896F6A8(Cpu *c);
void f_089A84DC(Cpu *c);

static void out76_b83(Cpu *c, uint32_t gdx, uint32_t glk, uint32_t gb, uint32_t adx, uint32_t alk,
                      uint32_t ab, void (*fn)(Cpu *), uint32_t b2, uint32_t b3) {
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
        ARG(0) = c->r[16] + 0x53;
        c->r[5] = 0x1E;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        int ground = ARG(0) == 0;
        ARG(0) = c->r[16];
        if (ground) { c->r[5] = gdx; c->r[6] = glk; c->r[31] = gb; f_088823E0(c); }
        else { c->r[5] = adx; c->r[6] = alk; c->r[31] = ab; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 clear the state (+7) on, airborne, 0x0886B144 (snd), speeds set (+100 5, y
 * -0x4800, x 3.5 or -3.5 by facing) and 0x08861848; else 0x089A84DC. */
static void launch_b144_1848(Cpu *c, uint32_t snd, uint32_t bs, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = snd; c->r[31] = bs; f_0886B144(c);
        ARG(0) = 0x50000;
        c->r[5] = 0xFFFFB800u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = 0x38000;
        if (c->r[5] != 0) ARG(0) = 0xFFFC8000u;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b2; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0896D098, out76_f6a8) { out76_b83(c, 1, 0x49, 0x0896D104u, 0xFFFFFFFBu, 0x44, 0x0896D0F0u, f_0896F6A8, 0x0896D10Cu, 0x0896D114u); }

SFA_FUNC(089A6F90, launch_b144_42) { launch_b144_1848(c, 0x42, 0x089A6FC8u, 0x089A6FFCu, 0x089A700Cu); }



void f_088D3DD8(Cpu *c);
void f_089C5BF4(Cpu *c);

/* (obj): 0x088D3DD8, 0x089C5BF4; without +77 it moves by its speeds; its +141 countdown: at 0 the
 * state (+4) on with +7 / +1 cleared. */
SFA_FUNC(089C5724, move_countdown_141) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3DD8(c);
    ARG(0) = c->r[16]; f_089C5BF4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 20);
        ARG(0) += c->r[5];
        c->r[5] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[6] + c->r[5];
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 141) - 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[16] + 141) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 7) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 0;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08978890(Cpu *c);

/* (obj): 0x0886B880; with +77 set cleared, 0x0886B68C (0x58) and 0x0886E3CC (8, 6) for it and its
 * owner; then with 0x0886B954 set the state (+7) on, move 0x19 and 0x0886DDCC, else 0x08978890. */
SFA_FUNC(089778F4, hit_then_move19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    f_0886B880(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x58; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 6; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 8; c->r[6] = 6; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_0886B954(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08978890(c); }
    else {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x19; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +77 set cleared, the state (+7) on and 0x0886B68C (0x27); then state 2 and 0x0886B144
 * (0x26) unless both that and the owner's +698 are clear; else 0x0886B880 and 0x0886B954; then
 * 0x08861848. */
SFA_FUNC(089781F8, hit_b144_26) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    int other = 1;
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x27; f_0886B68C(c);
        int set = c->r[2] != 0;
        ARG(0) = 2;
        if (!set) {
            ARG(0) = (uint32_t)S8(c->r[17] + 698);
            set = ARG(0) == 0;
            ARG(0) = 2;
            if (!set) ARG(0) = (uint32_t)S8(c->r[17] + 698);
        }
        if (set) {
            other = 0;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x26; f_0886B144(c);
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    if (other) {
        ARG(0) = c->r[16]; f_0886B880(c);
        ARG(0) = c->r[16]; f_0886B954(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887E560(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_08947BD0(Cpu *c);
void f_089C5B08(Cpu *c);

/* (obj): 0x088D3DD8; moved by its speeds (y speed by +108); landing on its parent's floor the state
 * (+7) on, +234 cleared, at the floor and 0x089C5B08 (4). */
SFA_FUNC(089C51DC, fall_to_parent_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    f_088D3DD8(c);
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 20);
    ARG(0) += c->r[5];
    c->r[5] = *W(c->r[16] + 100);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = *W(c->r[16] + 108);
    c->r[6] += c->r[5];
    *W(c->r[16] + 20) = c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 234) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 4; f_089C5B08(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): landed (0x08862004 set): state 6 at the floor, grounded, 0x092E124B +194 * 8 + 60,
 * 0x0887E560, 0x0886E3CC (8, 16) for itself and the owner, move 0xC, 0x0886B68C (+194 + 0x55) and
 * 0x0886DDCC; else 0x08947BD0. */
SFA_FUNC(08944BBC, land_e3cc_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08947BD0(c); }
    else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 6;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) <<= 16;
        c->r[17] = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[17] << 3;
        c->r[5] = 0x092E0000u;
        *B(c->r[16] + 73) = 0;
        ARG(0) += 0x3C;
        c->r[5] += 0x1228;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0887E560(c);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xC; f_088616EC(c);
        c->r[5] = c->r[17] + 0x55;
        ARG(0) = c->r[16]; f_0886B68C(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_089A84DC(Cpu *c);
void f_089C9A50(Cpu *c);

/* (fighter): landed (0x08862004 set): the state (+7) on, grounded at the floor, 0x092E124B 30,
 * 0x0886E3CC (8, 8) for the owner and itself, 0x0886B68C (the 0x08A9E7F4 entry by +194), move 6 and
 * 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A6ED4, land_e3cc_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_089A84DC(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x092E1228u;
        ARG(0) = 0x1E;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08AA0000u;
        ARG(0) += ARG(0);
        c->r[5] += 0xFFFFE7F4u;
        ARG(0) += c->r[5];
        c->r[5] = *H(ARG(0));
        ARG(0) = c->r[16]; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 6; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, its holds cleared (+543 / +573 / +270 / +696), facing from +697,
 * +653 / +78 set, +542 / +643 3, +644 2, move 0x3B, knocked back (4.5 against facing), 0x08861848,
 * 0x089C9A50 and +262 set. */
SFA_FUNC(089C99A4, knockback_3b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 543) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 573) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 270) = 0;
    *B(c->r[16] + 696) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = 3;
    *B(c->r[16] + 653) = (uint8_t)c->r[17];
    *B(c->r[16] + 542) = (uint8_t)ARG(0);
    c->r[5] = 2;
    *B(c->r[16] + 643) = (uint8_t)ARG(0);
    *B(c->r[16] + 644) = (uint8_t)c->r[5];
    *B(c->r[16] + 78) = (uint8_t)c->r[17];
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x3B; f_088616EC(c);
    ARG(0) = 0xFFFB8000u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_089C9A50(c);
    *B(c->r[16] + 262) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08971C70(Cpu *c);

/* (obj): unless +77 is negative it moves (x by its speed, y at +102 plus +77) with 0x088219B0; else
 * the step (+5) on, the parent's +912 set, +82 64, y at +102, x speed tripled, 0x08971C70 and the
 * parent's 0x0886E3CC (8, 16); then 0x088215C4. */
SFA_FUNC(08970644, move_or_burst) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16] + 0x64;
    if ((int32_t)c->r[5] >= 0) {
        c->r[6] = *W(c->r[16] + 16);
        c->r[7] = *W(c->r[16] + 96);
        c->r[6] += c->r[7];
        *W(c->r[16] + 16) = c->r[6];
        c->r[6] = (uint32_t)S16(ARG(0) + 2);
        ARG(0) = c->r[16];
        c->r[5] += c->r[6];
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        f_088219B0(c);
    } else {
        c->r[5] = *B(c->r[16] + 5);
        c->r[6] = 1;
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = c->r[17] + 0x390;
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[5] = 0x40;
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) = (uint32_t)S16(ARG(0) + 2);
        c->r[6] = c->r[5] + c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + c->r[6];
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[16]; f_08971C70(c);
        ARG(0) = c->r[17];
        c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821424(Cpu *c);
void f_088768F0(Cpu *c);
void f_088769D8(Cpu *c);

/* (obj): unless the round is stopped: first (+6 clear) turned round, 0x088769D8 and +82 2; then the
 * +82 timer and at its end reset to state 1/1/0/0/0 with its x speed reversed and +100 from the
 * 0x08A6A5D8 table by +346; then 0x088768F0 and 0x08821424. */
SFA_FUNC(089288A4, turn_then_reset_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 6);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 11);
                c->r[5] = 1;
                *B(c->r[16] + 6) = (uint8_t)c->r[5];
                ARG(0) ^= 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; f_088769D8(c);
                ARG(0) = 2;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
            } else {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                c->r[5] = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
                int wait = (int32_t)ARG(0) >= 0;
                ARG(0) = 1;
                if (!wait) {
                    *B(c->r[16]) = (uint8_t)ARG(0);
                    c->r[5] = *W(c->r[16] + 96);
                    *B(c->r[16] + 4) = (uint8_t)ARG(0);
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 0;
                    ARG(0) = (uint32_t)S8(c->r[16] + 346);
                    *B(c->r[16] + 7) = 0;
                    c->r[5] = 0 - c->r[5];
                    *W(c->r[16] + 96) = c->r[5];
                    c->r[5] = 0x08A6A5D8u;
                    ARG(0) <<= 2;
                    ARG(0) += c->r[5];
                    ARG(0) = *W(ARG(0));
                    *W(c->r[16] + 100) = ARG(0);
                }
            }
        }
    }
    ARG(0) = c->r[16]; f_088768F0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);

/* (obj): 0x08861848, 0x0886B880; with +77 set it is cleared, +82 on, 0x0886B68C (0x54) and
 * 0x0886E3CC (8, 6) for both; then on 0x0886B954 state 6 and move 0x43 once +82 passes +194 + 3, else
 * the state (+7) on and move 0x42; always 0x0886DDCC. */
SFA_FUNC(089771C0, hits_then_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08861848(c);
    ARG(0) = c->r[16]; f_0886B880(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x54; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 6; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 8; c->r[6] = 6; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_0886B954(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_0886DDCC(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    ARG(0) += 3;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    {
        int past = ARG(0) != 0;
        ARG(0) = 6;
        if (past) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x43; f_088616EC(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
        } else {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x42; f_088616EC(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
        }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with +75 bit 7 and +240 clear the state (+7) on and move 0x17; else with +77 set it is
 * cleared, 0x0886E3CC (8, 6) for both and on 0x0886B68C (0x28) state 2, 0x0886B144 (0x26) and
 * 0x08861848; otherwise 0x0886B880, 0x0886B954 and 0x08861848. */
SFA_FUNC(089782A4, hit_or_b144) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 240);
        if (ARG(0) == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x17; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 6; f_0886E3CC(c);
        ARG(0) = c->r[17];
        c->r[5] = 8; c->r[6] = 6; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x28; f_0886B68C(c);
        int set = c->r[2] != 0;
        ARG(0) = 2;
        if (set) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x26; f_0886B144(c);
            ARG(0) = c->r[16]; f_08861848(c);
            goto done;
        }
    }
    ARG(0) = c->r[16]; f_0886B880(c);
    ARG(0) = c->r[16]; f_0886B954(c);
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


void f_08821330(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_08971BE8(Cpu *c);
void f_08971DA8(Cpu *c);

/* (obj): the step (+4) on, 0x08971DA8, +9 2, +82 10; placed by its parent's (+88) 0x08821330 side
 * (+0x170 drifting right, or +0x10 drifting left for a parent facing 1), +22 0x20, y 0x20 up, +78
 * and +86 from the parent's +337, 0x08971BE8, +164 from the parent, 0x0882196C (0x08A8C940 word) and
 * 0x088215C4. */
SFA_FUNC(089704F0, place_from_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08971DA8(c);
    ARG(0) = 2;
    c->r[5] = 0xA;
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = c->r[17]; f_08821330(c);
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) = c->r[2];
    if (c->r[5] == 0) {
        c->r[5] = 0x8000;
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0) + 18) + 0x170;
    } else {
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0) + 18) + 0x10;
    }
    c->r[5] = 0x20;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 0x200000;
    *W(c->r[16] + 100) = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    ARG(0) = c->r[16];
    *B(c->r[16] + 78) = (uint8_t)c->r[5]; f_08971BE8(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    c->r[5] = 0x08A90000u;
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    *W(c->r[16] + 164) = ARG(0);
    ARG(0) = 0x08A8C90Cu;
    c->r[5] = *W(ARG(0) + 52);
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_088D2E28(Cpu *c);
void f_088D3BEC(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_08947BD0(Cpu *c);
void f_08977BF8(Cpu *c);
void f_089C5B08(Cpu *c);

/* (fighter): with +77 1 state 3, airborne, the 0x08A762E4 speed set by +194 (16 bytes) and by the
 * 0x08821330 side (+0xC0 below +18) mirrored when facing, else the x speeds stopped when facing;
 * then 0x0886DDCC; otherwise 0x08947BD0. */
SFA_FUNC(0894451C, launch_speed_set) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 1;
    *W(c->r[29] + 20) = c->r[31];
    {
        int no = c->r[5] != ARG(0);
        c->r[5] = 3;
        if (no) { ARG(0) = c->r[16]; f_08947BD0(c); goto done; }
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 73) = (uint8_t)ARG(0);
    ARG(0) = c->r[6] << 4;
    c->r[5] = 0x08A762E4u;
    *B(c->r[16] + 77) = 0;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) += 4;
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) += 4;
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) += 4;
    *W(c->r[16] + 104) = c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    *W(c->r[16] + 108) = c->r[5]; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    ARG(0) = *B(c->r[16] + 11);
    if (c->r[5] != 0) {
        if (ARG(0) == 0) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        } else {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    } else if (ARG(0) != 0) {
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): without a partner (+88) 0x08977BF8; with the owner's +112 negative or the round paused
 * 0x0886469C; else +236 8, a jump toward the 0x08821330 side (+0x154, or +0x2C for a partner facing
 * 1; x step (target - x) / 32), +82 32, y 4 falling 0x4000, airborne, facing opposite the partner
 * and move 0x13. */
SFA_FUNC(08977C34, jump_to_partner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[17] == 0) { ARG(0) = c->r[16]; f_08977BF8(c); goto done; }
    ARG(0) = (uint32_t)S16(ARG(0) + 112);
    {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = 0x092E0000u;
        int stop = neg;
        if (!neg) {
            ARG(0) = (uint32_t)S8(0x092E1228u + 13);
            stop = ARG(0) != 0;
            ARG(0) = 8;
        }
        if (stop) { ARG(0) = c->r[16]; f_0886469C(c); goto done; }
    }
    *B(c->r[16] + 236) = (uint8_t)ARG(0);
    *B(c->r[16] + 193) = 0;
    *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16]; f_08821330(c);
    c->r[6] = *B(c->r[17] + 11);
    c->r[5] = c->r[2];
    ARG(0) = 0x154;
    if (c->r[6] != 0) ARG(0) = 0x2C;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    ARG(0) <<= 16;
    ARG(0) -= c->r[6];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 5);
    c->r[5] = 0x20;
    *W(c->r[16] + 96) = ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = 0x40000;
    c->r[5] = 0xFFFFC000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = c->r[5];
    ARG(0) = 1;
    *W(c->r[16] + 104) = 0;
    *B(c->r[16] + 73) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[16];
    c->r[5] ^= 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = 0x13; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3DD8; with +76 set it is live and drifts half its x speed, and when +123 was set it
 * is cleared with 0x088D2E28 (0x15) every other time (+142); with +77 2 (and +123 not 1) state 1
 * and 0x089C5B08 (2); with +77 set state 2, y reversed, +141 30 and on 0x088D3BEC 0x088D2E28
 * (0x12). */
SFA_FUNC(089C50DC, drift_bounce) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); f_088D3DD8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[17] = 2;
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 1;
        c->r[6] = (uint32_t)((int32_t)ARG(0) >> 1);
        c->r[7] = *W(c->r[16] + 16);
        c->r[6] >>= 31;
        *B(c->r[16]) = (uint8_t)c->r[5];
        ARG(0) += c->r[6];
        *B(c->r[16] + 234) = 0;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        ARG(0) = c->r[7] + ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 123);
        *W(c->r[16] + 16) = ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 142);
            *B(c->r[16] + 123) = 0;
            if (ARG(0) == 0) {
                ARG(0) = c->r[16];
                c->r[5] = 0x15; f_088D2E28(c);
            }
            ARG(0) = (uint32_t)S8(c->r[16] + 142) ^ 1;
            *B(c->r[16] + 142) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == c->r[17]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        c->r[5] = 1;
        int one = ARG(0) == c->r[5];
        *B(c->r[16] + 77) = 0;
        if (!one) {
            ARG(0) = 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 2; f_089C5B08(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 100);
        c->r[5] = 2;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = 0 - ARG(0);
        c->r[5] = 0x1E;
        *W(c->r[16] + 100) = ARG(0);
        *B(c->r[16] + 141) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; f_088D3BEC(c);
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) { c->r[5] = 0x12; f_088D2E28(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


void f_088616EC(Cpu *c);
void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c);
void f_088D2ED8(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (obj): with +77 set it is cleared and, while its owner stands (+112 positive) and +832 is clear,
 * 0x088D2ED8 (0x24 the first time, +828 on, else 0x25); otherwise the state (+7) on and move 1;
 * then 0x0886B880 and with +828 set +832 set on 0x0886B954 (or with the owner's +698 clear the state
 * on and move 1); always 0x088D3EC0 unless moved. */
SFA_FUNC(089C9D6C, hold_count_2ed8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = (uint32_t)S16(c->r[17] + 112);
        int move = (int32_t)ARG(0) <= 0;
        if (!move) {
            ARG(0) = *W(c->r[16] + 832);
            move = ARG(0) != 0;
        }
        if (move) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1; f_088616EC(c);
            goto done;
        }
        ARG(0) = *W(c->r[16] + 828);
        int again = ARG(0) != 0;
        ARG(0) += 1;
        if (!again) {
            *W(c->r[16] + 828) = ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x24; f_088D2ED8(c);
        } else {
            ARG(0) = c->r[16];
            c->r[5] = 0x25; f_088D2ED8(c);
        }
    }
    ARG(0) = c->r[16]; f_0886B880(c);
    ARG(0) = *W(c->r[16] + 828);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        c->r[18] = 1;
        if (ARG(0) == 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 1; f_088616EC(c);
            goto done;
        }
        ARG(0) = c->r[16];
        c->r[5] = c->r[17]; f_0886B954(c);
        if (c->r[2] == c->r[18]) *W(c->r[16] + 832) = c->r[18];
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08861A14(Cpu *c);
void f_08861BCC(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887E560(Cpu *c);
void f_088823E0(Cpu *c);
void f_088D2E28(Cpu *c);
void f_088D3BEC(Cpu *c);
void f_08947BD0(Cpu *c);
void f_08978BEC(Cpu *c);
void f_089C5B08(Cpu *c);
void f_089C5B90(Cpu *c);
void f_089C5BF4(Cpu *c);

/* The 088FF0DC/0899B7AC hit (fighter): with +77 set the state (+7) on, +237 -1, +82 0x1E00, 0x088823E0 (-2, 0x4E airborne,
 * else -6, 0x4C) and the five +848.. words cleared; then 0x08861848. */
static void hit_clear_slots(Cpu *c, uint32_t base) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E00;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = 0xFFFFFFFEu; c->r[6] = 0x4E; c->r[31] = base + 0x4C; f_088823E0(c); }
        else { c->r[5] = 0xFFFFFFFAu; c->r[6] = 0x4C; c->r[31] = base + 0x64; f_088823E0(c); }
        for (uint32_t off = 0x350; off <= 0x370; off += 8) *W(c->r[16] + off) = 0;
        ARG(0) = 3;
        c->r[5] = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = base + 0xF8; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(0899B7AC, hit_clear_slots_b) { hit_clear_slots(c, 0x0899B7ACu); }

/* (fighter): by +77: clear 0x08947BD0; 15 the 0x092E124B shake (+194 * 8 + 0x3C), 0x0886E3CC (8,
 * 16) for both, 0x0887E560, 0x08861848 and 0x0886B68C (+194 + 0x4A); else state 6, airborne, the
 * owner's +698 set, 0x0886B144 (0x39) and a launch (x from the 0x08A76320 table by +194, mirrored
 * when facing 1; y +194 + 6, y step -0x8400); then 0x0886DDCC. */
SFA_FUNC(089446E8, launch_or_shake) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0xF;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08947BD0(c); goto done; }
    c->r[17] = (uint32_t)S8(c->r[16] + 194);
    if (ARG(0) == c->r[5]) {
        ARG(0) = (c->r[17] << 3) + 0x3C;
        c->r[5] = 0x092E1228u;
        *B(c->r[16] + 77) = 0;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 8; c->r[6] = 0x10; f_0886E3CC(c);
        ARG(0) = c->r[16]; f_0887E560(c);
        ARG(0) = c->r[16]; f_08861848(c);
        c->r[5] = c->r[17] + 0x4A;
        ARG(0) = c->r[16]; f_0886B68C(c);
    } else {
        ARG(0) = 6;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = 1;
        ARG(0) = *W(c->r[16] + 92);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        *B(ARG(0) + 698) = (uint8_t)c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x39; f_0886B144(c);
        ARG(0) = (c->r[17] << 2) + 0x08A76320u;
        ARG(0) = *W(ARG(0));
        c->r[5] = c->r[17] << 16;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = c->r[5] + 0x60000;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFF7C00u;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08978BEC on +77; with +75 bit 7 the owner's +702 cleared, 0x0887C408 (+337, 0x2E)
 * and by +194: 2+ state 0 (+236 11, +671/+591 set) and move 0x18; 1 state 12 and move 0x44; 0
 * state 8, move 0x45 and grounded; each then 0x0886DEC8; else 0x08861BCC and with the owner's +75
 * bit 7 0x08861A14 (0x1A, 2), then 0x08861848. */
SFA_FUNC(089773CC, land_pick_by_level) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; f_08978BEC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        *B(c->r[17] + 702) = 0;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x2E; f_0887C408(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = (int32_t)ARG(0) < 2;
        int low = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 1;
        if (!low) {
            ARG(0) = 0xB;
            *B(c->r[16] + 236) = (uint8_t)ARG(0);
            *B(c->r[16] + 7) = 0;
            ARG(0) = 1;
            *B(c->r[17] + 671) = (uint8_t)ARG(0);
            *B(c->r[16] + 671) = (uint8_t)ARG(0);
            *B(c->r[16] + 591) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x18; f_088616EC(c);
            ARG(0) = c->r[16]; f_0886DEC8(c);
        } else {
            int zero = ARG(0) != 0;
            ARG(0) = 0xC;
            if (zero) {
                ARG(0) = 8;
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
                c->r[5] = 0x45; f_088616EC(c);
                ARG(0) = c->r[16]; f_0886DEC8(c);
                ARG(0) = (uint32_t)S16(c->r[16] + 132);
                *H(c->r[16] + 20) = 0;
                *H(c->r[16] + 22) = (uint16_t)ARG(0);
            } else {
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
                c->r[5] = 0x44; f_088616EC(c);
                ARG(0) = c->r[16]; f_0886DEC8(c);
            }
        }
        goto done;
    }
    ARG(0) = c->r[16]; f_08861BCC(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 75) & 0x80;
    {
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!set) { ARG(0) = c->r[16]; f_08861848(c); goto done; }
    }
    c->r[5] = 0x1A; c->r[6] = 2; f_08861A14(c);
    ARG(0) = c->r[16]; f_08861848(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): with its parent's (+88) +76 clear the state (+7) on, +141 30, a hop (x 4 mirrored when
 * facing 1, y 8), 0x089C5B08 (0x50) and on 0x088D3BEC 0x088D2E28 (0x13); else 0x089C5B90, held to
 * the parent unless its +127 is positive, +234 and the live flag from the +296 script byte for
 * both, and 0x089C5BF4. */
SFA_FUNC(089C5610, held_or_hop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 76);
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x1E;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 141) = (uint8_t)c->r[5];
        ARG(0) = 0x40000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x80000;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0;
        if (ARG(0) != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x50; f_089C5B08(c);
        ARG(0) = c->r[16]; f_088D3BEC(c);
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) { c->r[5] = 0x13; f_088D2E28(c); }
        goto done;
    }
    ARG(0) = c->r[16]; f_089C5B90(c);
    ARG(0) = (uint32_t)S8(c->r[17] + 127);
    if ((int32_t)ARG(0) <= 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[17] + 96);
        ARG(0) -= c->r[5];
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = *W(c->r[17] + 20);
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = *W(c->r[16] + 296);
    ARG(0) = *B(ARG(0) + 1);
    {
        int more = ARG(0) != 0;
        ARG(0) = 1;
        if (!more) {
            *B(c->r[16] + 234) = 0;
            *B(c->r[16]) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = *W(c->r[17] + 296);
    ARG(0) = *B(ARG(0) + 1);
    if (ARG(0) == 0) {
        *B(c->r[17] + 234) = 0;
        *B(c->r[17] + 123) = 0;
    } else {
        ARG(0) = (uint32_t)S8(c->r[17] + 123);
        int set = ARG(0) != 0;
        ARG(0) = 1;
        if (set) *B(c->r[17] + 234) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_089C5BF4(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088D3D94(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_088D3E9C(Cpu *c);
void f_089C5B08(Cpu *c);
void f_089C5BF4(Cpu *c);

/* (obj): 0x088D3DD8 and moved (x unless held by +123); with its parent's (+88) +539 set state 4, a
 * hop (x 6 mirrored when facing 1, y 8, y step -0x6000) and 0x089C5B08 (3); else landing at the
 * parent's floor: held while the parent is in 1/0/8 state 3 and reset (live, 0x089C5B08 (+194 +
 * 8)), otherwise the state on and 0x089C5B08 (2). */
SFA_FUNC(089C4EC8, move_or_land_5b08) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88); f_088D3DD8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) == 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        c->r[5] += c->r[6];
        *W(c->r[16] + 16) = c->r[5];
    }
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 100);
    c->r[5] += c->r[6];
    *W(c->r[16] + 20) = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[17] + 539);
    if (c->r[5] != 0) {
        ARG(0) = 4;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x60000;
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0x80000;
        *W(c->r[16] + 100) = ARG(0);
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = c->r[5];
        if (ARG(0) != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16];
        c->r[5] = 3; f_089C5B08(c);
        goto done;
    }
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    {
        int below = c->r[6] != 0;
        c->r[6] = ARG(0);
        if (!below) goto done;
    }
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = 1;
    *H(c->r[16] + 20) = 0;
    if (c->r[6] != ARG(0)) goto next;
    c->r[5] = *B(c->r[17] + 4);
    if (c->r[5] != ARG(0)) goto next;
    ARG(0) = *B(c->r[17] + 5);
    if (ARG(0) != 0) goto next;
    ARG(0) = *B(c->r[17] + 6);
    c->r[5] = 8;
    {
        int other = ARG(0) != c->r[5];
        ARG(0) = 3;
        if (other) goto next;
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 234) = 0;
    *B(c->r[16] + 123) = 0;
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16]) = (uint8_t)ARG(0);
    c->r[5] += 8;
    ARG(0) = c->r[16]; f_089C5B08(c);
    goto done;
next:
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 2; f_089C5B08(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, timers and flags cleared, +255 5, the 0x08AAE4AC tables into +356/+128/
 * +200, 0x088D3E9C (0), 0x088D3D94 (0x08AAE05C, 5), 0x089C5BF4; placed 0x100 behind its parent's
 * (+88) facing with x 4 the other way, 0xD0 above it, y -8, and its look copied (+24, +12, +13,
 * +11, +1/+140/+171 set). */
SFA_FUNC(089C53E4, child_behind_parent) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4);
    *H(c->r[16] + 112) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 112);
    *B(c->r[16] + 7) = 0;
    *H(c->r[16] + 114) = (uint16_t)ARG(0);
    ARG(0) = 5;
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 255) = (uint8_t)ARG(0);
    *W(c->r[16] + 356) = 0x08AAE4ACu;
    *W(c->r[16] + 128) = 0x08AAF22Cu;
    *W(c->r[16] + 200) = 0x08AAEFA6u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; f_088D3E9C(c);
    *B(c->r[16] + 78) = 0;
    *B(c->r[16] + 142) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x08AADFA8u + 0xB4;
    c->r[6] = 5; f_088D3D94(c);
    ARG(0) = c->r[16]; f_089C5BF4(c);
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    if (c->r[5] == 0) {
        ARG(0) -= 0x100;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = 0x40000;
    } else {
        ARG(0) += 0x100;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = 0xFFFC0000u;
    }
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 22) + 0xD0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0xFFF80000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = 0;
    ARG(0) = *H(c->r[17] + 24);
    c->r[5] = 1;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *B(c->r[16] + 140) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)S8(c->r[17] + 12);
    c->r[6] = 1;
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 13);
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 1) = (uint8_t)c->r[6];
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 171) = (uint8_t)c->r[5];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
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

SFA_FUNC(08900AF4, call_76678_b) { framed_call_tails536(c, 0x20, 16, f_08876678, 0x08900B04u); }

SFA_FUNC(08900B10, call_76744_b) { framed_call_tails536(c, 0x20, 16, f_08876744, 0x08900B20u); }



void f_089B2E2C(Cpu *c);
void f_089B2EA8(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b, else
 * `a`. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089B2DF0, pick_5_b2e2c) {
    ARG(1) = *B(ARG(0) + 5);
    ra20_pick(c, ARG(1) != 0, f_089B2E2C, 0x089B2E0Cu, f_089B2EA8, 0x089B2E20u);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887E14C(Cpu *c);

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

static void step_on(uint32_t x) { *B(x + 7) = (uint8_t)(*B(x + 7) + 1); }

/* (x): with +77 set the step on and 0x0887E14C; then 0x08861848. */
static void flag77_step_then_61848(Cpu *c, uint32_t ra1, uint32_t ra2) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) { step_on(x); call_x(c, x, f_0887E14C, ra1); }
    call_x(c, x, f_08861848, ra2);
    frame_x_out(c);
}

SFA_FUNC(0899B9D4, flag77_step_d) { flag77_step_then_61848(c, 0x0899BA00u, 0x0899BA08u); }

/* (x): with the step +7 set: 0x08861848, then a +75 hit marks the hit target (+92)'s +543 5 and
 * 0x0886469C; else a +77 of 3 clears it and nudges +18 by 0x30 toward the facing +11. Without
 * the step: a +77 sets the step 1, clears it and runs 0x0887E14C; then 0x08861848. */
SFA_FUNC(08943C7C, hit_or_nudge) {
    c->r[5] = *B(ARG(0) + 7);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) {
        call_x(c, x, f_08861848, 0x08943C9Cu);
        if (S8(x + 75) < 0) {
            ARG(0) = *W(x + 92);
            *B(ARG(0) + 543) = 5;
            c->r[5] = 5;
            call_x(c, x, f_0886469C, 0x08943CD4u);
        } else if (S8(x + 77) == 3) {
            c->r[5] = *B(x + 11);
            *B(x + 77) = 0;
            int32_t px = S16(x + 18);
            *H(x + 18) = (uint16_t)(c->r[5] != 0 ? px + 0x30 : px - 0x30);
        }
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 7) = 1;
            *B(x + 77) = 0;
            call_x(c, x, f_0887E14C, 0x08943D24u);
        }
        call_x(c, x, f_08861848, 0x08943D2Cu);
    }
    frame_x_out(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DC78(Cpu *c);
void f_0887E14C(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails540(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails540(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails540(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails540(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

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
    ra20_pick_tails540(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

/* (x): a hit (+75) steps on with action `act`; else the +77 clear and 0x08861848. */
static void hit_action(Cpu *c, uint32_t act, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails540(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = act;
        call_x_tails540(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails540(c, x, f_0887E14C, ra_flag); }
        call_x_tails540(c, x, f_08861848, ra_run);
    }
    frame_x_out_tails540(c);
}

/* (x): the +82 timer down; at 0 +4 1 (with +73 set), +5 0, +6 3, +7 1 and 0x0886DC78, else
 * 0x08861848. */
SFA_FUNC(08967B44, timer82_land_m) {
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    int done = ARG(1) == 0;
    if (done) {
        ARG(2) = (uint32_t)S8(ARG(0) + 73);
        ARG(1) = 1;
        if (ARG(2) != 0) *B(ARG(0) + 4) = 1;
        ARG(2) = 3;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 3;
        *B(ARG(0) + 7) = 1;
    }
    ra20_pick_tails540(c, done, f_08861848, 0x08967B6Cu, f_0886DC78, 0x08967B9Cu);
}

SFA_FUNC(08973D24, timer82_land_n) { timer82_land(c, 0x08973D80u, 0x08973D4Cu); }

SFA_FUNC(0898AAE0, timer82_land_p) { timer82_land(c, 0x0898AB3Cu, 0x0898AB08u); }

SFA_FUNC(089A65C0, timer82_land_s) { timer82_land(c, 0x089A6608u, 0x089A661Cu); }

/* (x): +82 down by 0x100; when its high byte runs out the landing (step 1 first) and
 * 0x0886DC78, else 0x08861848. */
SFA_FUNC(0899B8B4, timer82_hi_land_b) {
    *H(ARG(0) + 82) = (uint16_t)(S16(ARG(0) + 82) - 0x100);
    ARG(1) = (uint32_t)S16(ARG(0) + 82) & 0xFF00;
    int done = ARG(1) == 0;
    if (done) {
        ARG(1) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(1) != 0) {
            *B(ARG(0) + 7) = 1;
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 3;
            ARG(1) = 3;
        } else ARG(1) = 1;
    }
    ra20_pick_tails540(c, done, f_08861848, 0x0899B8E0u, f_0886DC78, 0x0899B910u);
}

SFA_FUNC(089C98C0, hit_action_41) { hit_action(c, 0x41, 0x089C98F0u, 0x089C9910u, 0x089C9918u); }

SFA_FUNC(089C965C, timer82_land_x) { timer82_land(c, 0x089C96B8u, 0x089C9684u); }



void f_08861848(Cpu *c);
void f_0886DC78(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick_tails543(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): the byte timer +83 down; at 0 the landing (+73) and 0x0886DC78, else 0x08861848. */
static void timer83_land(Cpu *c, uint32_t ra_land, uint32_t ra_run) {
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)c->r[6];
    int done = (int8_t)c->r[6] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] != 0) {
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 3;
            *B(ARG(0) + 7) = 1;
            c->r[6] = 3;
        }
        c->r[5] = 1;
    }
    ra20_pick_tails543(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

/* (x): the +82 timer down; at 0 the landing (+73) and 0x0886DC78, else 0x08861848. */
SFA_FUNC(08943B88, timer82_land_y) {
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(2);
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    int done = ARG(1) == 0;
    if (done) {
        ARG(1) = (uint32_t)S8(ARG(0) + 73);
        if (ARG(1) != 0) {
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 3;
            *B(ARG(0) + 7) = 1;
            ARG(2) = 3;
        }
        ARG(1) = 1;
    }
    ra20_pick_tails543(c, done, f_08861848, 0x08943BC4u, f_0886DC78, 0x08943BECu);
}

SFA_FUNC(0896D124, timer83_land_e) { timer83_land(c, 0x0896D178u, 0x0896D18Cu); }



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887E14C(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails544(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails544(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails544(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): with the step set a hit (+75) marks the target (+92)'s +543 5 and runs 0x0886469C, else
 * 0x08861848; without, a +77 sets the step 1 (0x0887E14C), then 0x08861848. */
SFA_FUNC(08943D3C, hit_mark_or_flag) {
    c->r[5] = *B(ARG(0) + 7);
    uint32_t x = frame_x_in_tails544(c);
    if (c->r[5] != 0) {
        if (S8(x + 75) < 0) {
            ARG(0) = *W(x + 92);
            c->r[5] = 5;
            *B(ARG(0) + 543) = 5;
            call_x_tails544(c, x, f_0886469C, 0x08943D74u);
        } else call_x_tails544(c, x, f_08861848, 0x08943D84u);
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 7) = 1;
            *B(x + 77) = 0;
            call_x_tails544(c, x, f_0887E14C, 0x08943DA8u);
        }
        call_x_tails544(c, x, f_08861848, 0x08943DB0u);
    }
    frame_x_out_tails544(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0887E14C(Cpu *c);
void f_088D3180(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_089C5B30(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails546(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails546(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails546(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): 0x088D3DD8, x moves by its speeds (+16 by +96, +20 by +100); below the owner's (+88)
 * floor +132 it lands there (step on, +234 0, +20 0, +22 the floor) with 0x089C5B30. */
SFA_FUNC(089C5588, fall_to_owner_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(x + 88);
    f_088D3DD8(c);
    uint32_t vx = *W(x + 96), y = *W(x + 20);
    *W(x + 16) = *W(x + 16) + vx;
    *W(x + 20) = y + *W(x + 100);
    if (S16(x + 22) < S16(c->r[17] + 132)) {
        *B(x + 234) = 0;
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[4] = (uint32_t)S16(c->r[17] + 132);
        *H(x + 20) = 0;
        *H(x + 22) = (uint16_t)c->r[4];
        call_x_tails546(c, x, f_089C5B30, 0x089C55FCu);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): a hit (+75) steps on with the speeds 0x18000 / 0x40000 / 0 / -0x2000, 0x088D3180 and
 * action 0x40; else the +77 clear and 0x08861848. */
SFA_FUNC(089C9720, hit_launch_40) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in_tails546(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        *W(x + 100) = 0x40000;
        *W(x + 96) = 0x18000;
        *W(x + 104) = 0;
        *W(x + 108) = 0xFFFFE000u;
        call_x_tails546(c, x, f_088D3180, 0x089C976Cu);
        c->r[5] = 0x40;
        call_x_tails546(c, x, f_088616EC, 0x089C9778u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails546(c, x, f_0887E14C, 0x089C9798u); }
        call_x_tails546(c, x, f_08861848, 0x089C97A0u);
    }
    frame_x_out_tails546(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887E14C(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails547(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails547(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails547(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): step 0: a hit (+75) sets the step 1 with action 0x23 (0x24 with +193), else the +77
 * clear and 0x08861848; later a hit runs 0x0886469C, else 0x08861848. */
SFA_FUNC(089A66A8, step0_hit_23_24) {
    uint32_t x = frame_x_in_tails547(c);
    c->r[5] = *B(x + 7);
    int32_t hit = S8(x + 75);
    if (c->r[5] != 0) {
        if (hit < 0) call_x_tails547(c, x, f_0886469C, 0x089A672Cu);
        else call_x_tails547(c, x, f_08861848, 0x089A673Cu);
    } else if (hit < 0) {
        *B(x + 7) = 1;
        c->r[5] = (uint32_t)S8(x + 193);
        c->r[5] = (c->r[5] != 0 ? 0x24 : 0x23) & 0xFFFF;
        call_x_tails547(c, x, f_088616EC, 0x089A66ECu);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x_tails547(c, x, f_0887E14C, 0x089A670Cu); }
        call_x_tails547(c, x, f_08861848, 0x089A6714u);
    }
    frame_x_out_tails547(c);
}



void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D440(Cpu *c);
void f_0886DC78(Cpu *c);
void f_088823E0(Cpu *c);
void f_08993004(Cpu *c);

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

SFA_FUNC(0898F518, jump_attack_steps_f) {
    static const struct jump_attack j = {
        0x0898F548u, 0x0898F550u, 0x0898F568u, 0x0898F578u,
        1, 0x49, 0x0898F5C0u, 0xFFFFFFFBu, 0x44, 0x0898F5D8u,
        f_08993004, 0x0898F5E0u, 0x0898F5E8u, 0x0898F61Cu, 0x0898F648u, 1,
    };
    jump_attack_run(c, &j);
}



void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08869D18(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887C408(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in_tails560(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}

static void frame_x_out_tails560(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void call_x_tails560(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x): a timed effect. Step 0 starts it (step 1, +96 / +100 the 2-frame cycle over the frames
 * 0x24..0x26, +82 0x7F, +820 2, +262 1, +696 0, two 0x39 effects (2, 3) tied to x by +88,
 * action 0). Then while +77 is clear: unless +80, every third frame (+820) 0x0886CA2C (1); the
 * +96 cycle puts the frame +100 into +656; +82 counts down, at -1 the effect 0x223 (by +337) and
 * the end (0x0886469C). Under 95 left +262 clears and, on the 1P side, the end comes once
 * 0x08869D18 lets go; otherwise 0x08861848. */
SFA_FUNC(0898F368, timed_effect_cycle) {
    uint32_t x = frame_x_in_tails560(c);
    uint32_t s = *B(x + 7);
    if (s == 0) {
        *B(x + 7) = 1;
        c->r[5] = 2;
        *W(x + 96) = 2;
        *W(x + 100) = 0x24;
        c->r[6] = 0x7F;
        *H(x + 82) = 0x7F;
        *W(x + 820) = 2;
        *B(x + 262) = 1;
        *B(x + 696) = 0;
        ARG(0) = 0x39; c->r[5] = 2; f_08822EAC(c);
        if (c->r[2] != 0) {
            *W(c->r[2] + 88) = x;
            ARG(0) = 0x39; c->r[5] = 3; f_08822EAC(c);
            if (c->r[2] != 0) *W(c->r[2] + 88) = x;
        }
        c->r[5] = 0;
        call_x_tails560(c, x, f_088616EC, 0x0898F3F4u);
        goto out;
    }
    if (S8(x + 77) != 0) { call_x_tails560(c, x, f_08861848, 0x0898F410u); goto out; }
    if (S8(x + 80) == 0) {
        int32_t t = (int32_t)*W(x + 820) - 1;
        *W(x + 820) = (uint32_t)t;
        if (t < 0) {
            *W(x + 820) = 2;
            c->r[5] = 1;
            call_x_tails560(c, x, f_0886CA2C, 0x0898F444u);
        }
    }
    int32_t t = (int32_t)*W(x + 96) - 1;
    *W(x + 96) = (uint32_t)t;
    if (t < 0) {
        uint32_t f = *W(x + 100);
        *W(x + 96) = 2;
        c->r[5] = f + 1;
        *B(x + 656) = (uint8_t)f;
        *W(x + 100) = c->r[5];
        if (!((int32_t)c->r[5] < 39)) *W(x + 100) = 0x24;
    }
    int32_t left = S16(x + 82) - 1;
    c->r[5] = (uint32_t)left << 16;
    *H(x + 82) = (uint16_t)left;
    if ((int16_t)left < 0) {
        c->r[5] = (uint32_t)S8(x + 337);
        c->r[6] = 0x223;
        call_x_tails560(c, x, f_0887C408, 0x0898F4A8u);
        call_x_tails560(c, x, f_0886469C, 0x0898F4B0u);
        goto out;
    }
    if (S16(x + 82) < 95) {
        int side = S8(x + 373);
        *B(x + 262) = 0;
        if (side == 0) {
            call_x_tails560(c, x, f_08869D18, 0x0898F4D8u);
            if (c->r[2] == 0) { call_x_tails560(c, x, f_0886469C, 0x0898F4E8u); goto out; }
        }
        call_x_tails560(c, x, f_08861848, 0x0898F4F8u);
    } else call_x_tails560(c, x, f_08861848, 0x0898F508u);
out:
    frame_x_out_tails560(c);
}


void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_08944480(Cpu *c);
void f_0894496C(Cpu *c);
void f_08944DF8(Cpu *c);
void f_08944480(Cpu *c); void f_0894496C(Cpu *c);

/* (fighter): ticked; at the end of the frame flag +237 cleared, +7 on and throw 0x53: caught step 4, +82
   cleared, +240 by strength from 0x08A90284 and move 0x41. */
SFA_FUNC(0897713C, grab_53) {
    gaddr o = ARG(0);
    ARG(0) = o; f_08861848(c);
    if (S8(o + 77) == 0) {
        *B(o + 237) = 0;
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        ARG(0) = o; ARG(1) = 0x53; f_0886A6D4(c);
        if (c->r[2] != 0) {
            int32_t s = S8(o + 194);
            *B(o + 7) = 4; *H(o + 82) = 0;
            *H(o + 240) = (uint16_t)S16(0x08A90284u + (uint32_t)(s + s));
            ARG(0) = o; ARG(1) = 0x41; f_088616EC(c);
        }
    }
}

/* (fighter): throw 0x50 (0x51 with +543): caught step 2, the meter by 0x14, 0x08837098, move 0xA and
   0x0886DDCC; missed special 9 from step 0 through 0x08944DF8. */
SFA_FUNC(0894496C, grab_50) {
    gaddr o = ARG(0);
    ARG(0) = o; ARG(1) = S8(o + 543) != 0 ? 0x51 : 0x50; f_0886A6D4(c);
    if (c->r[2] != 0) {
        *B(o + 7) = 2;
        ARG(0) = o; ARG(1) = 0x14; f_0886CA2C(c);
        ARG(0) = o; f_08837098(c);
        ARG(0) = o; ARG(1) = 0xA; f_088616EC(c);
        ARG(0) = o; f_0886DDCC(c);
    } else {
        *B(o + 236) = 9; *B(o + 7) = 0;
        ARG(0) = o; f_08944DF8(c);
    }
}

/* (fighter): +262 = 1, step 1, move strength + 0x21, the meter by 5, 0x08837098, +502 = 1 in the air, then
   the throw 0x0894496C. */
SFA_FUNC(089448FC, grab_50_start) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; c->r[16] = o;
    int32_t s = S8(o + 194);
    *W(c->r[29] + 20) = s1; c->r[17] = 1;
    *B(o + 262) = 1; *B(o + 7) = 1;
    *W(c->r[29] + 24) = ra;
    ARG(0) = o; ARG(1) = (uint32_t)(s + 0x21) & 0xFFFF; f_088616EC(c);
    ARG(0) = o; ARG(1) = 5; f_0886CA2C(c);
    ARG(0) = o; f_08837098(c);
    if (S8(o + 80) != 0) *B(o + 502) = 1;
    ARG(0) = o; f_0894496C(c);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}

/* (fighter): throw 0x3E + strength (0x4A + with a choice, +3 with +543): caught step 2, the meter by 0x14,
   0x08837098, move 5 and 0x0886DDCC; missed step 7 and ticked. */
SFA_FUNC(08944480, grab_3e) {
    gaddr o = ARG(0);
    uint32_t n = S8(o + 386) >= 0 ? 0x4A : 0x3E;
    n += (uint32_t)S8(o + 194);
    if (S8(o + 543) != 0) n += 3;
    ARG(0) = o; ARG(1) = n; f_0886A6D4(c);
    if (c->r[2] != 0) {
        *B(o + 7) = 2;
        ARG(0) = o; ARG(1) = 0x14; f_0886CA2C(c);
        ARG(0) = o; f_08837098(c);
        ARG(0) = o; ARG(1) = 5; f_088616EC(c);
        ARG(0) = o; f_0886DDCC(c);
    } else { *B(o + 7) = 7; ARG(0) = o; f_08861848(c); }
}

/* (fighter): +262 = 1, step 1, +640 cleared, the meter by 5, 0x08837098, move strength + 0x28, +502 = 1 in
   the air, then the throw 0x08944480. */
SFA_FUNC(08944410, grab_3e_start) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = s1; c->r[16] = o; c->r[17] = 1;
    *B(o + 262) = 1; *B(o + 7) = 1; *B(o + 640) = 0;
    *W(c->r[29] + 24) = ra;
    ARG(0) = o; ARG(1) = 5; f_0886CA2C(c);
    ARG(0) = o; f_08837098(c);
    ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 194) + 0x28) & 0xFFFF; f_088616EC(c);
    if (S8(o + 80) != 0) *B(o + 502) = 1;
    ARG(0) = o; f_08944480(c);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}

/* (fighter): ticked until its animation ends; then the throw by strength from 0x08A9E7D8: caught +7 on,
   the meter by 0x14, move 4 and 0x0886DDCC; missed step 8 and move 1. */
SFA_FUNC(089A6D4C, grab_tab_e7d8) {
    gaddr o = ARG(0);
    if (S8(o + 75) >= 0) { ARG(0) = o; f_08861848(c); }
    else {
        ARG(0) = o; ARG(1) = (uint32_t)S8(0x08A9E7D8u + (uint32_t)S8(o + 194)); f_0886A6D4(c);
        if (c->r[2] != 0) {
            *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
            ARG(0) = o; ARG(1) = 0x14; f_0886CA2C(c);
            ARG(0) = o; ARG(1) = 4; f_088616EC(c);
            ARG(0) = o; f_0886DDCC(c);
        } else { *B(o + 7) = 8; ARG(0) = o; ARG(1) = 1; f_088616EC(c); }
    }
}

/* (fighter): while +73 is set 0x08862004 waits (ticked unless +77 bit 7) and then clears it with +22 =
   +132; then with +77 set (bit 7 clear) it is cleared and throw 0x37: caught step 4, ticked and
   0x0886DEC8; missed +7 on, +73 = 1, a hop (y 5.0, brake -0.375, x by strength from 0x08A901F4 towards
   the facing) and ticked. Otherwise ticked. */
SFA_FUNC(089768D8, grab_37_hop) {
    gaddr o = ARG(0);
    if (S8(o + 73) != 0) {
        ARG(0) = o; f_08862004(c);
        if (c->r[2] == 0) {
            if ((S8(o + 77) & 0x80) == 0) { ARG(0) = o; f_08861848(c); }
            return;
        }
        *B(o + 73) = 0; *H(o + 22) = *H(o + 132);
    }
    int32_t k = S8(o + 77);
    if ((k & 0x80) || k == 0) { ARG(0) = o; f_08861848(c); }
    else {
        *B(o + 77) = 0;
        ARG(0) = o; ARG(1) = 0x37; f_0886A6D4(c);
        if (c->r[2] != 0) {
            *B(o + 7) = 4;
            ARG(0) = o; f_08861848(c);
            ARG(0) = o; f_0886DEC8(c);
        } else {
            *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
            *B(o + 73) = 1;
            *W(o + 100) = 0x50000; *W(o + 108) = 0xFFFFA000u; *W(o + 104) = 0;
            *W(o + 96) = *W(0x08A901F4u + ((uint32_t)S8(o + 194) << 2));
            if (*B(o + 11) == 0) *W(o + 96) = 0u - *W(o + 96);
            ARG(0) = o; f_08861848(c);
        }
    }
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08935E6C(Cpu *c);
void f_08935F04(Cpu *c);
void f_089376A8(Cpu *c);

/* (fighter): the part's stick read into +78 until the part's +32 is set; at +77 = 1 +7 on, +77 cleared,
   +73 = 1 and a jump straight up by strength from 0x08A707C8 (rise, brake 12 further on); ticked. A frame
   keeping s0, s1. */
SFA_FUNC(08935B08, part_jump_07c8) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = s1; c->r[17] = 1;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 24) = ra;
    c->r[16] = o;
    if (S8(o + 0x3A0 + 32) == 0) { ARG(0) = o; f_08935F04(c); }
    if (S8(o + 77) == 1) {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 77) = 0; *B(o + 73) = 1;
        *W(o + 104) = 0; *W(o + 96) = 0;
        gaddr t = 0x08A707C8u + ((uint32_t)S8(o + 194) << 2);
        *W(o + 100) = *W(t); *W(o + 108) = *W(t + 12);
    }
    ARG(0) = o; f_08861848(c);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}

/* (fighter): the part's stick until its +32 is set, 0x089376A8; landed 0x08935E6C; within 0x18 above
   the ground with the part's +32 +7 on and move strength + 0xF; otherwise ticked. A frame keeping s0,
   s1 (the part). */
SFA_FUNC(08935B9C, part_land_e6c) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = s1;
    gaddr q = o + 0x3A0; c->r[17] = q;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 24) = ra;
    c->r[16] = o;
    if (S8(q + 32) == 0) { ARG(0) = o; f_08935F04(c); }
    ARG(0) = o; f_089376A8(c);
    int32_t a = S16(o + 132), b = S16(o + 22);
    if (!(a < b)) { ARG(0) = o; f_08935E6C(c); }
    else if ((int32_t)((uint32_t)(a + 0x18) & 0xFFFF) < (int32_t)((uint32_t)b & 0xFFFF) && S8(q + 32) != 0) {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 194) + 0xF) & 0xFFFF; f_088616EC(c);
    } else { ARG(0) = o; f_08861848(c); }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}



void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): ticked; without a frame flag +237 cleared, +7 steps on and +573 from the table at `tab`
   by 0x0886E294. */
static void tick_573(Cpu *c, gaddr tab, int sgn, uint32_t b1, uint32_t b2) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter(c, o, sv);
    call1(c, o, f_08861848, b1);
    if (S8(o + 77) == 0) {
        uint32_t st = *B(o + 7);
        *B(o + 237) = 0;
        *B(o + 7) = (uint8_t)(st + 1);
        call1(c, o, f_0886E294, b2);
        gaddr a = c->r[2] + tab;
        *B(o + 573) = sgn ? (uint8_t)S8(a) : *B(a);
    }
    leave(c, sv);
}

SFA_FUNC(088F0324, move_tick_573) { tick_573(c, 0x08A43B54u, 1, 0x088F0338u, 0x088F035Cu); }



void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);

static void bump(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves154(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves154(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_moves154(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves154(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static gaddr by_strength(gaddr tab, gaddr o, uint32_t size) { return tab + (uint32_t)S8(o + 194) * size; }

/* (fighter): without frame byte +76 +7 steps on, +73 = 1 and a jump by strength (0x08A8DEB8: x, y; y
   fall -0.65625); ticked. */
SFA_FUNC(0896DA24, move_tick_76_jump) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in(c, &ra);
    if (S8(o + 76) == 0) {
        gaddr e = by_strength(0x08A8DEB8u, o, 8);
        bump(o + 7); *B(o + 73) = 1;
        *W(o + 104) = 0; *W(o + 96) = *W(e); *W(o + 100) = *W(e + 4); *W(o + 108) = 0xFFFF5800u;
    }
    call1_moves154(c, o, f_08861848, 0x0896DA88u);
    frame_out_moves154(c, ra);
}

/* (fighter): without a frame flag +7 steps on, +73 = 1, x 1.5 and a jump by strength (0x08A9AE0C); ticked. */
SFA_FUNC(0899BB50, move_tick_77_jump4) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in(c, &ra);
    if (S8(o + 77) == 0) {
        bump(o + 7); *B(o + 73) = 1;
        *W(o + 96) = 0x18000;
        gaddr e = by_strength(0x08A9AE0Cu, o, 8);
        *W(o + 104) = 0;
        *W(o + 100) = *W(e); *W(o + 108) = *W(e + 4);
    }
    call1_moves154(c, o, f_08861848, 0x0899BBB4u);
    frame_out_moves154(c, ra);
}

/* (fighter): ticked; unless frame byte +76 is negative +237 cleared, +7 steps on, 0x0886E294 and +573
   from 0x08A9AE58 by its +194 (0 with +81). */
SFA_FUNC(0899BE64, move_tick_573_k) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves154(c, o, sv);
    call1_moves154(c, o, f_08861848, 0x0899BE78u);
    if (S8(o + 76) >= 0) {
        uint32_t st = *B(o + 7);
        *B(o + 237) = 0; *B(o + 7) = (uint8_t)(st + 1);
        call1_moves154(c, o, f_0886E294, 0x0899BE9Cu);
        *B(o + 573) = S8(o + 81) != 0 ? 0 : *B(0x08A9AE58u + (uint32_t)S8(o + 194));
    }
    leave_moves154(c, sv);
}

/* (fighter): without a frame flag +7 steps on (to step 6 unless strength 2), a jump (x 3.0, y 5.0 / -0.5),
   +73 = 1; ticked. */
SFA_FUNC(0899BED4, move_tick_77_jump5) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in(c, &ra);
    if (S8(o + 77) == 0) {
        int32_t k = S8(o + 194);
        bump(o + 7);
        if (k != 2) *B(o + 7) = 6;
        *W(o + 96) = 0x30000; *W(o + 104) = 0; *W(o + 100) = 0x50000; *W(o + 108) = 0xFFFF8000u;
        *B(o + 73) = 1;
    }
    call1_moves154(c, o, f_08861848, 0x0899BF38u);
    frame_out_moves154(c, ra);
}

/* (fighter): ticked; without a frame flag +237 cleared, +7 steps on, 0x0886E294 and +573 from 0x08A4BA8C
   by its +194 (0 with +81). */
SFA_FUNC(088FE090, move_tick_573_m) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves154(c, o, sv);
    call1_moves154(c, o, f_08861848, 0x088FE0A4u);
    if (S8(o + 77) == 0) {
        uint32_t st = *B(o + 7);
        *B(o + 237) = 0; *B(o + 7) = (uint8_t)(st + 1); *B(o + 77) = 0;
        call1_moves154(c, o, f_0886E294, 0x088FE0CCu);
        *B(o + 573) = S8(o + 81) != 0 ? 0 : *B(0x08A4BA8Cu + (uint32_t)S8(o + 194));
    }
    leave_moves154(c, sv);
}



void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);

static void bump_moves155(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves155(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in_moves155(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves155(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_moves155(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves155(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static gaddr by_strength_moves155(gaddr tab, gaddr o, uint32_t size) { return tab + (uint32_t)S8(o + 194) * size; }

/* (fighter): without a frame flag +7 steps on, +73 = 1 and the four speeds by strength (16 bytes each;
   order x, y, x brake, y fall unless `xy_swapped`); ticked. */
static void tick_77_speeds(Cpu *c, gaddr tab, int xy_swapped, uint32_t back) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in_moves155(c, &ra);
    if (S8(o + 77) == 0) {
        bump_moves155(o + 7);
        gaddr e = by_strength_moves155(tab, o, 16);
        *B(o + 73) = 1;
        if (!xy_swapped) {
            *W(o + 96) = *W(e); *W(o + 100) = *W(e + 4); *W(o + 104) = *W(e + 8); *W(o + 108) = *W(e + 12);
        } else {
            *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4); *W(o + 100) = *W(e + 8); *W(o + 108) = *W(e + 12);
        }
    }
    call1_moves155(c, o, f_08861848, back);
    frame_out_moves155(c, ra);
}

SFA_FUNC(0898FAD4, move_tick_77_speeds_b) { tick_77_speeds(c, 0x08A96664u, 0, 0x0898FB3Cu); }

/* (fighter): ticked; unless frame byte +76 is negative +237 cleared, +7 steps on, 0x0886E294 and +573
   from 0x08A9AEA8 by its +194 (6 with +81). */
SFA_FUNC(0899C2C8, move_tick_573_n) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves155(c, o, sv);
    call1_moves155(c, o, f_08861848, 0x0899C2DCu);
    if (S8(o + 76) >= 0) {
        uint32_t st = *B(o + 7);
        *B(o + 237) = 0; *B(o + 7) = (uint8_t)(st + 1);
        call1_moves155(c, o, f_0886E294, 0x0899C300u);
        *B(o + 573) = S8(o + 81) != 0 ? 6 : *B(0x08A9AEA8u + (uint32_t)S8(o + 194));
    }
    leave_moves155(c, sv);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887C614(Cpu *c);
void f_0896F62C(Cpu *c);

static void bump_moves161(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves161(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in_moves161(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves161(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_moves161(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves161(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): flies (+16 by +96, +20 by +100 by +108); once falling +7 steps on, +820 = strength and move
   9 + strength; else ticked. */
SFA_FUNC(08963D80, move_fly_then_9_b) {
    gaddr o = ARG(0);
    uint32_t ra;
    *W(o + 16) = *W(o + 16) + *W(o + 96);
    uint32_t vy = *W(o + 100);
    *W(o + 20) = *W(o + 20) + vy;
    uint32_t v = vy + *W(o + 108);
    frame_in_moves161(c, &ra);
    *W(o + 100) = v;
    if ((int32_t)v < 0) {
        int32_t k = S8(o + 194);
        bump_moves161(o + 7);
        *W(o + 820) = (uint32_t)k;
        call2(c, o, (uint32_t)(k + 9) & 0xFFFF, f_088616EC, 0x08963DECu);
    } else call1_moves161(c, o, f_08861848, 0x08963DC0u);
    frame_out_moves161(c, ra);
}

/* (fighter): +543 = 2; ticked; unless the frame flag is negative +237 cleared, +7 steps on and +573 from
   0x08A8DEB4 by its +194 (with +81: by 0x0886E294). */
SFA_FUNC(0896D9AC, move_tick_573_p) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves161(c, o, sv);
    *B(o + 543) = 2;
    call1_moves161(c, o, f_08861848, 0x0896D9CCu);
    if (S8(o + 77) >= 0) {
        uint32_t st = *B(o + 7);
        *B(o + 237) = 0; *B(o + 7) = (uint8_t)(st + 1);
        call1_moves161(c, o, f_0886E294, 0x0896D9F0u);
        uint32_t i = S8(o + 81) == 0 ? (uint32_t)S8(o + 194) : c->r[2];
        *B(o + 573) = (uint8_t)S8(0x08A8DEB4u + i);
    }
    leave_moves161(c, sv);
}

/* (fighter): 0x0896F62C; at or below the floor it lands (+7 on, +20 / +73 cleared, +83 = 90, cue 0x22 /
   0x23); ticked. */
SFA_FUNC(0896DA94, move_land_90_tick) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_moves161(c, o, sv);
    call1_moves161(c, o, f_0896F62C, 0x0896DAA8u);
    int32_t floor = S16(o + 132);
    if (!((int32_t)((uint32_t)floor & 0xFFFF) < (int32_t)((uint32_t)S16(o + 22) & 0xFFFF))) {
        uint32_t st = *B(o + 7);
        *H(o + 22) = (uint16_t)floor;
        *B(o + 7) = (uint8_t)(st + 1);
        *H(o + 20) = 0; *B(o + 73) = 0; *B(o + 0x53) = 0x5A;
        call1_moves161(c, o, f_0887C614, 0x0896DAF4u);
    }
    call1_moves161(c, o, f_08861848, 0x0896DAFCu);
    leave_moves161(c, sv);
}


void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);
void f_088FE670(Cpu *c);

static void call1_moves168(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves168(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves168(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): ticked; on frame byte +76 +237 cleared, +7 steps on, 0x0886E294 and +573 from 0x08A4BAAC by
   strength (0 with +81); without a frame flag 0x088FE670. */
SFA_FUNC(088FE2FC, move_tick_573_s) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves168(c, o, sv);
    call1_moves168(c, o, f_08861848, 0x088FE310u);
    if (S8(o + 76) != 0) {
        uint32_t st = *B(o + 7);
        *B(o + 237) = 0; *B(o + 7) = (uint8_t)(st + 1);
        call1_moves168(c, o, f_0886E294, 0x088FE334u);
        *B(o + 573) = S8(o + 81) != 0 ? 0 : *B(0x08A4BAACu + (uint32_t)S8(o + 194));
    }
    if (S8(o + 77) == 0) call1_moves168(c, o, f_088FE670, 0x088FE370u);
    leave_moves168(c, sv);
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089B7598(Cpu *c);

static void call1_moves169(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves169(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in_moves169(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves169(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_moves169(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves169(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): the +82 wait runs down; past 0 +237 cleared, +7 steps on, +573 from 0x08A6DB80 by strength
   (entry 3 with +81) and move 0x1D; else ticked. */
SFA_FUNC(08931328, move_wait_then_1d) {
    gaddr o = ARG(0); uint32_t ra;
    uint32_t t = (uint32_t)S16(o + 82) - 1;
    frame_in_moves169(c, &ra);
    *H(o + 82) = (uint16_t)t;
    if ((int16_t)t < 0) {
        uint32_t st = *B(o + 7);
        *B(o + 237) = 0; *B(o + 7) = (uint8_t)(st + 1);
        uint32_t i = S8(o + 81) == 0 ? (uint32_t)S8(o + 194) : 3;
        *B(o + 573) = (uint8_t)S8(0x08A6DB80u + i);
        call2_moves169(c, o, 0x1D, f_088616EC, 0x0893138Cu);
    } else call1_moves169(c, o, f_08861848, 0x089313A0u);
    frame_out_moves169(c, ra);
}

/* (character): the part ticked; frame flag 2 plays bank voice 0x15; frame flag 3 steps +7 on (with +820
   = 1 also voice 0xC and +820 cleared) and clears +262. */
SFA_FUNC(089B60A0, part_flag_voices_b) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves169(c, o, sv);
    call1_moves169(c, o, f_088D3EC0, 0x089B60B4u);
    if (S8(o + 77) == 2) { *B(o + 77) = 0; call2_moves169(c, o, 0x15, f_088D2E04, 0x089B60D4u); }
    if (S8(o + 77) == 3) {
        uint32_t st = *B(o + 7);
        *B(o + 77) = 0;
        uint32_t n = *W(o + 820);
        *B(o + 7) = (uint8_t)(st + 1);
        if (n == 1) { call2_moves169(c, o, 0xC, f_088D2E04, 0x089B610Cu); *W(o + 820) = 0; }
        *B(o + 262) = 0;
    }
    leave_moves169(c, sv);
}

/* (character): the part ticked, 0x089B7598; frame flag n steps it n toward its facing; ended: +7 steps on
   with move 0x26 + strength. */
SFA_FUNC(089B698C, part_step_end_26) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves169(c, o, sv);
    call1_moves169(c, o, f_088D3EC0, 0x089B69A0u);
    call1_moves169(c, o, f_089B7598, 0x089B69A8u);
    int32_t d = S8(o + 77);
    if (d != 0) {
        int32_t x = S16(o + 18);
        *H(o + 18) = (uint16_t)(*B(o + 11) != 0 ? x + d : x - d);
        *B(o + 77) = 0;
    }
    if (S8(o + 75) < 0) {
        uint32_t st = *B(o + 7);
        int32_t k = S8(o + 194);
        *B(o + 7) = (uint8_t)(st + 1);
        call2_moves169(c, o, (uint32_t)(k + 0x26), f_088616EC, 0x089B6A00u);
    }
    leave_moves169(c, sv);
}



void f_08861848(Cpu *c);
void f_0887C614(Cpu *c);

static void call1_moves172(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves172(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves172(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): a frame flag lands it (+7 on, +73 cleared, cue 0x22 / 0x23); otherwise it slides by +96
   toward_moves172 its facing (stopping once +96 is negative); ticked. */
SFA_FUNC(08902B0C, move_flag_land_or_slide) {
    gaddr o = ARG(0); uint32_t sv[2];
    int32_t k = S8(o + 77);
    enter_moves172(c, o, sv);
    if (k != 0) {
        uint32_t st = *B(o + 7);
        *B(o + 73) = 0; *B(o + 7) = (uint8_t)(st + 1);
        call1_moves172(c, o, f_0887C614, 0x08902B3Cu);
    } else {
        uint32_t v = *W(o + 96);
        if ((int32_t)v < 0) { *W(o + 104) = 0; *W(o + 96) = 0; }
        uint32_t d = *B(o + 11) == 0 ? 0u - v : v;
        uint32_t cur = *W(o + 96);
        *W(o + 16) = *W(o + 16) + d;
        *W(o + 96) = cur + *W(o + 104);
    }
    call1_moves172(c, o, f_08861848, 0x08902B88u);
    leave_moves172(c, sv);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D31EC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089A8524(Cpu *c);
void f_089CA064(Cpu *c);

static void bump_moves173(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves173(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves173(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves173(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves173(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): without a frame flag +7 steps on, 0x089A8524, +73 = 1 and a jump by strength (0x08A9E80C: x
   toward the facing, y; fall -0.25); ticked. */
SFA_FUNC(089A7180, move_flag_jump_8524) {
    gaddr o = ARG(0); uint32_t sv[2];
    int32_t k = S8(o + 77);
    enter_moves173(c, o, sv);
    if (k == 0) {
        bump_moves173(o + 7);
        call1_moves173(c, o, f_089A8524, 0x089A71ACu);
        int32_t s = S8(o + 194);
        *B(o + 73) = 1;
        gaddr e = 0x08A9E80Cu + ((uint32_t)s << 3);
        *W(o + 108) = 0xFFFFC000u; *W(o + 104) = 0;
        *W(o + 100) = *W(e + 4);
        uint32_t vx = *W(e);
        *W(o + 96) = *B(o + 11) == 0 ? 0u - vx : vx;
    }
    call1_moves173(c, o, f_08861848, 0x089A71FCu);
    leave_moves173(c, sv);
}

/* (character): the part ticked, 0x088D31EC, 0x089CA064; when 0x088D35D0 gives 1, +73 cleared, +7 steps
   on, 0x088D36D0, cue 0x22, 0x088D3960 (0, 0), move 0x38 + strength and +262 cleared. */
SFA_FUNC(089C9470, part_arrive_38_b) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves173(c, o, sv);
    call1_moves173(c, o, f_088D3EC0, 0x089C9484u);
    call1_moves173(c, o, f_088D31EC, 0x089C948Cu);
    call1_moves173(c, o, f_089CA064, 0x089C9494u);
    call1_moves173(c, o, f_088D35D0, 0x089C949Cu);
    if (c->r[2] == 1) {
        uint32_t st = *B(o + 7);
        *B(o + 73) = 0; *B(o + 7) = (uint8_t)(st + 1);
        call1_moves173(c, o, f_088D36D0, 0x089C94C0u);
        call1_moves173(c, o, f_088D2DBC, 0x089C94C8u);
        ARG(0) = o; ARG(1) = 0; ARG(2) = 0; c->r[31] = 0x089C94D8u; f_088D3960(c);
        call2_moves173(c, o, (uint32_t)(S8(o + 194) + 0x38), f_088616EC, 0x089C94E8u);
        *B(o + 262) = 0;
    }
    leave_moves173(c, sv);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_088FE670(Cpu *c);

static void call1_moves178(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves178(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves178(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves178(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): ticked; ended: +7 steps on with the four speeds by strength (0x08A4BAB0: x, x brake, y, fall)
   and move 0x1E + strength; else 0x088FE670 until a frame flag. */
SFA_FUNC(088FE380, move_end_jump_1e) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves178(c, o, sv);
    call1_moves178(c, o, f_08861848, 0x088FE394u);
    if (S8(o + 75) < 0) {
        uint32_t st = *B(o + 7);
        int32_t s = S8(o + 194);
        *B(o + 7) = (uint8_t)(st + 1);
        gaddr e = 0x08A4BAB0u + ((uint32_t)s << 4);
        *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4); *W(o + 100) = *W(e + 8); *W(o + 108) = *W(e + 12);
        call2_moves178(c, o, (uint32_t)(s + 0x1E) & 0xFFFF, f_088616EC, 0x088FE40Cu);
    } else if (S8(o + 77) == 0) call1_moves178(c, o, f_088FE670, 0x088FE3B4u);
    leave_moves178(c, sv);
}


void f_08861848(Cpu *c);

static void call1_moves180(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves180(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves180(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void speeds4(gaddr o, gaddr e) {
    *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4); *W(o + 100) = *W(e + 8); *W(o + 108) = *W(e + 12);
}

/* (fighter): ticked; without a frame flag +7 steps on, 32 toward its facing, +73 = 1 and the four speeds
   by 4 x strength (0x08A9E770: x, x brake, y, fall). */
SFA_FUNC(089A67F4, move_tick_shift_jump_b) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves180(c, o, sv);
    call1_moves180(c, o, f_08861848, 0x089A6808u);
    if (S8(o + 77) == 0) {
        uint32_t st = *B(o + 7);
        int32_t x = S16(o + 18);
        *B(o + 7) = (uint8_t)(st + 1);
        int32_t d = *B(o + 11) != 0 ? 0x20 : -0x20;
        int32_t s = S8(o + 194);
        *H(o + 18) = (uint16_t)(x + d);
        int32_t i = (int16_t)(s << 2);
        *B(o + 73) = 1;
        speeds4(o, 0x08A9E770u + ((uint32_t)i << 2));
    }
    leave_moves180(c, sv);
}



void f_088616EC(Cpu *c);

static void bump_moves181(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call2_moves181(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves181(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves181(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): with the guard (+78) step 6 and a brake of 0.5 back from the facing, else +7 on, +82 = 60
   and x 8.0 toward the facing; move 0x3D and +262 = 1. */
SFA_FUNC(089BCDA4, move_guard_or_dash_3d) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves181(c, o, sv);
    uint32_t f = *B(o + 11);
    if (S8(o + 78) != 0) {
        *B(o + 7) = 6; *W(o + 104) = 0xFFFF8000u;
        if (f == 0) *W(o + 104) = 0u - *W(o + 104);
        call2_moves181(c, o, 0x3D, f_088616EC, 0x089BCDECu);
    } else {
        bump_moves181(o + 7);
        *H(o + 82) = 0x3C; *W(o + 96) = 0xFFF80000u; *W(o + 104) = 0;
        if (f == 0) *W(o + 96) = 0u - *W(o + 96);
        call2_moves181(c, o, 0x3D, f_088616EC, 0x089BCE30u);
    }
    *B(o + 262) = 1;
    leave_moves181(c, sv);
}


void f_088616EC(Cpu *c);
void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08863208(Cpu *c);
void f_0886E3CC(Cpu *c);

static void call1_moves186(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves186(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in_moves186(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves186(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_moves186(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves186(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): the +82 wait runs down (ticked); out, knocked out without life; else +116 = 4 and with
   +702 step 5 and move 0x19, without it step 4, +283 by 8, at the floor and move 0x1B (list 2). */
SFA_FUNC(0885E550, fighter_hit_wait_down) {
    gaddr o = ARG(0); uint32_t ra;
    uint32_t t = (uint32_t)S16(o + 82) - 1;
    frame_in_moves186(c, &ra);
    *H(o + 82) = (uint16_t)t;
    if ((int16_t)t != 0) call1_moves186(c, o, f_08861848, 0x0885E578u);
    else if (S16(o + 112) < 0) call1_moves186(c, o, f_08863208, 0x0885E598u);
    else if (S8(o + 702) != 0) {
        *B(o + 116) = 4; *B(o + 7) = 5;
        call2_moves186(c, o, 0x19, f_08861724, 0x0885E5F4u);
    } else {
        int32_t k = S8(o + 283);
        *B(o + 116) = 4;
        int32_t floor = S16(o + 132);
        *B(o + 7) = 4;
        *B(o + 283) = (uint8_t)(k + 8);
        *W(o + 20) = (uint32_t)floor << 16;
        call2_moves186(c, o, 0x1B, f_08861724, 0x0885E5D4u);
    }
    frame_out_moves186(c, ra);
}

/* (fighter): ticked on a frame flag; else it rises (+73 = 1, +20 by +100 by +108) and once falling +7
   steps on, +820 = 2 x strength + 1, move 0x1D + strength and the hit cue 0x0886E3CC (9, 12 x +820 +
   12); else ticked. */
SFA_FUNC(088F0380, move_rise_1d_cue) {
    gaddr o = ARG(0); uint32_t sv[2];
    int32_t k = S8(o + 77);
    enter_moves186(c, o, sv);
    if (k != 0) call1_moves186(c, o, f_08861848, 0x088F03A0u);
    else {
        uint32_t vy = *W(o + 100);
        *B(o + 73) = 1;
        *W(o + 20) = *W(o + 20) + vy;
        uint32_t nv = vy + *W(o + 108);
        *W(o + 100) = nv;
        if ((int32_t)nv >= 0) call1_moves186(c, o, f_08861848, 0x088F03D8u);
        else {
            uint32_t st = *B(o + 7);
            int32_t s = S8(o + 194);
            *B(o + 7) = (uint8_t)(st + 1);
            *W(o + 820) = (uint32_t)((s << 1) + 1);
            call2_moves186(c, o, (uint32_t)(s + 0x1D) & 0xFFFF, f_088616EC, 0x088F040Cu);
            uint32_t n = *W(o + 820);
            ARG(0) = o; ARG(1) = 9; ARG(2) = ((n + n + n) << 2) + 0xC; c->r[31] = 0x088F042Cu; f_0886E3CC(c);
        }
    }
    leave_moves186(c, sv);
}


void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);

static void call1_moves195(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves195(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves195(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* The step `tab` [index] with ARG0 = o (ARG1 holds the step's address, as the original leaves it). */
static void table_step(Cpu *c, gaddr o, gaddr tab, uint32_t index, uint32_t back) {
    uint32_t fn = *W(tab + (index << 2));
    ARG(0) = o; ARG(1) = fn;
    c->r[31] = back; rt_call_indirect(c, fn);
}

/* (fighter): the throw's step from `tab` by +7, then the opponent placed and posed (0x0886DDCC). */
static void throw_step(Cpu *c, gaddr tab, uint32_t b0, uint32_t b1) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves195(c, o, sv);
    table_step(c, o, tab, *B(o + 7), b0);
    call1_moves195(c, o, f_0886DDCC, b1);
    leave_moves195(c, sv);
}

SFA_FUNC(089198E0, throw_step_e) { throw_step(c, 0x08A64384u, 0x08919910u, 0x08919918u); }

/* (fighter): ticked; frame flag +76 places the fighter from the opponent (0x0886DEC8), else the
   opponent from the fighter (0x0886DDCC). */
SFA_FUNC(08978890, throw_place_by_flag) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves195(c, o, sv);
    call1_moves195(c, o, f_08861848, 0x089788A4u);
    if (S8(o + 76) != 0) call1_moves195(c, o, f_0886DEC8, 0x089788B8u);
    else call1_moves195(c, o, f_0886DDCC, 0x089788C8u);
    leave_moves195(c, sv);
}



void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887D144(Cpu *c);
void f_088D34F4(Cpu *c);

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

static void bump_moves217(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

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

/* (character): +7 on, the meter by 4, 0x08837098, move `base` + strength and +262 = 1. */
static void part_special(Cpu *c, int32_t base, uint32_t b0, uint32_t b1, uint32_t b2) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves217(c, o, sv);
    bump_moves217(o + 7);
    call2_moves217(c, o, 4, f_088D34F4, b0);
    call1_moves217(c, o, f_08837098, b1);
    call2_moves217(c, o, (uint32_t)(S8(o + 194) + base), f_088616EC, b2);
    *B(o + 262) = 1;
    leave_moves217(c, sv);
}

/* (fighter): +7 on, 144 meter spent, 0x088370D8, 0x0887D144 and move 0x2A. */
SFA_FUNC(088F096C, super_start_2a) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves217(c, o, sv);
    bump_moves217(o + 7);
    call2_moves217(c, o, 0xFFFFFF70u, f_0886CA2C, 0x088F0990u);
    call1_moves217(c, o, f_088370D8, 0x088F0998u);
    call1_moves217(c, o, f_0887D144, 0x088F09A0u);
    call2_moves217(c, o, 0x2A, f_088616EC, 0x088F09ACu);
    leave_moves217(c, sv);
}

/* (fighter): +262 = 1, step 1, +696 cleared, the meter by 1, 0x08837098 and move 0x2E. */
SFA_FUNC(088FA4D4, special_start_2e) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves217(c, o, sv);
    *B(o + 262) = 1; *B(o + 7) = 1; *B(o + 696) = 0;
    call2_moves217(c, o, 1, f_0886CA2C, 0x088FA500u);
    call1_moves217(c, o, f_08837098, 0x088FA508u);
    call2_moves217(c, o, 0x2E, f_088616EC, 0x088FA514u);
    leave_moves217(c, sv);
}

SFA_FUNC(088F37A4, special_step1_14) { special_step1(c, 0x14, 0x088F37CCu, 0x088F37D4u, 0x088F37E8u); }

/* (fighter): +7 on, facing the opponent, +235 = 1, the meter by 1 and move 8 of its list. */
SFA_FUNC(089259A4, special_face_8) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves217(c, o, sv);
    uint32_t st = *B(o + 7);
    int32_t face = S8(o + 697);
    *B(o + 7) = (uint8_t)(st + 1);
    *B(o + 11) = (uint8_t)face; *B(o + 235) = 1;
    call2_moves217(c, o, 1, f_0886CA2C, 0x089259DCu);
    call2_moves217(c, o, 8, f_08861674, 0x089259E8u);
    leave_moves217(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by 5, 0x088370D8 and move 0. */
SFA_FUNC(089A6CF8, special_start_0) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves217(c, o, sv);
    bump_moves217(o + 7); *B(o + 262) = 1;
    call2_moves217(c, o, 5, f_0886CA2C, 0x089A6D28u);
    call1_moves217(c, o, f_088370D8, 0x089A6D30u);
    call2_moves217(c, o, 0, f_088616EC, 0x089A6D3Cu);
    leave_moves217(c, sv);
}

/* (fighter): step 1, +262 = 1, the meter by strength + 4 and move 8 + strength. */
SFA_FUNC(089A712C, special_start_8) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves217(c, o, sv);
    *B(o + 7) = 1; *B(o + 262) = 1;
    call2_moves217(c, o, (uint32_t)(S8(o + 194) + 4), f_0886CA2C, 0x089A715Cu);
    call2_moves217(c, o, by_str(o, 8), f_088616EC, 0x089A7170u);
    leave_moves217(c, sv);
}

SFA_FUNC(089B5B28, part_special_6) { part_special(c, 6, 0x089B5B4Cu, 0x089B5B54u, 0x089B5B64u); }

SFA_FUNC(089C7984, part_special_4) { part_special(c, 4, 0x089C79A8u, 0x089C79B0u, 0x089C79C0u); }



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D34F4(Cpu *c);
void f_08939BF4(Cpu *c);
void f_08944300(Cpu *c);

static void call1_moves219(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves219(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves219(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves219(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static uint32_t by_str_moves219(gaddr o, uint32_t base) { return (uint32_t)(S8(o + 194) + (int32_t)base) & 0xFFFF; }

static void step_on_moves219(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* (fighter): +7 on, +262 = 1, the meter by 7, 0x08837098, +551 cleared and move 0xC + strength. */
SFA_FUNC(0896D1CC, special_start_c) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves219(c, o, sv);
    step_on_moves219(o); *B(o + 262) = 1;
    call2_moves219(c, o, 7, f_0886CA2C, 0x0896D1FCu);
    call1_moves219(c, o, f_08837098, 0x0896D204u);
    int32_t s = S8(o + 194);
    *B(o + 551) = 0;
    call2_moves219(c, o, (uint32_t)(s + 0xC) & 0xFFFF, f_088616EC, 0x0896D21Cu);
    leave_moves219(c, sv);
}

/* (fighter): +7 on, +696 cleared, +262 = 1, the meter by 7, 0x08837098 and move 0x14 + strength. */
SFA_FUNC(0898FA74, special_start_14_696) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves219(c, o, sv);
    step_on_moves219(o); *B(o + 696) = 0; *B(o + 262) = 1;
    call2_moves219(c, o, 7, f_0886CA2C, 0x0898FAA8u);
    call1_moves219(c, o, f_08837098, 0x0898FAB0u);
    call2_moves219(c, o, by_str_moves219(o, 0x14), f_088616EC, 0x0898FAC4u);
    leave_moves219(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by 9, 0x08837098 and move 0xB + 2 x strength. */
SFA_FUNC(0899BAF0, special_start_b_2k) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves219(c, o, sv);
    step_on_moves219(o); *B(o + 262) = 1;
    call2_moves219(c, o, 9, f_0886CA2C, 0x0899BB20u);
    call1_moves219(c, o, f_08837098, 0x0899BB28u);
    call2_moves219(c, o, (uint32_t)((S8(o + 194) << 1) + 0xB) & 0xFFFF, f_088616EC, 0x0899BB40u);
    leave_moves219(c, sv);
}

/* (fighter): +7 on, +502 / +262 = 1, the meter by 2, 0x08837098 and move 8 + strength. */
SFA_FUNC(0899BCC0, special_start_8_502_b) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves219(c, o, sv);
    step_on_moves219(o); *B(o + 502) = 1; *B(o + 262) = 1;
    call2_moves219(c, o, 2, f_0886CA2C, 0x0899BCF4u);
    call1_moves219(c, o, f_08837098, 0x0899BCFCu);
    call2_moves219(c, o, by_str_moves219(o, 8), f_088616EC, 0x0899BD10u);
    leave_moves219(c, sv);
}

/* (character): +696 cleared, +7 on, +820 cleared, the meter by 4, 0x08837098, move 0xF + strength and
   +262 = 1. */
SFA_FUNC(089B6040, part_special_f_820) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves219(c, o, sv);
    uint32_t st = *B(o + 7);
    *B(o + 696) = 0; *B(o + 7) = (uint8_t)(st + 1); *W(o + 820) = 0;
    call2_moves219(c, o, 4, f_088D34F4, 0x089B6070u);
    call1_moves219(c, o, f_08837098, 0x089B6078u);
    call2_moves219(c, o, (uint32_t)(S8(o + 194) + 0xF), f_088616EC, 0x089B6088u);
    *B(o + 262) = 1;
    leave_moves219(c, sv);
}

/* (fighter): step 1, +262 = 1, the meter by strength + 3, 0x08837098, +551 cleared and move 9 + 2 x
   strength. */
SFA_FUNC(08902590, special_start_9_2k) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves219(c, o, sv);
    *B(o + 7) = 1;
    int32_t s = S8(o + 194);
    *B(o + 262) = 1;
    call2_moves219(c, o, (uint32_t)(s + 3), f_0886CA2C, 0x089025C0u);
    call1_moves219(c, o, f_08837098, 0x089025C8u);
    int32_t s2 = S8(o + 194);
    *B(o + 551) = 0;
    call2_moves219(c, o, (uint32_t)((s2 << 1) + 9) & 0xFFFF, f_088616EC, 0x089025E4u);
    leave_moves219(c, sv);
}

/* (fighter): +7 on, +0x3C0 cleared, +262 = 1, the meter by 2, 0x08837098, 0x08939BF4 and move 0x27. */
SFA_FUNC(08935FBC, special_start_27) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves219(c, o, sv);
    step_on_moves219(o); *B(o + 0x3C0) = 0; *B(o + 262) = 1;
    call2_moves219(c, o, 2, f_0886CA2C, 0x08935FF4u);
    call1_moves219(c, o, f_08837098, 0x08935FFCu);
    call1_moves219(c, o, f_08939BF4, 0x08936004u);
    call2_moves219(c, o, 0x27, f_088616EC, 0x08936010u);
    leave_moves219(c, sv);
}

/* (fighter): +262 = 1, step 1, +640 cleared, +502 = 1, the meter by 7, 0x08837098, move 0x31 + strength
   and 0x08944300. */
SFA_FUNC(08944188, special_start_31) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves219(c, o, sv);
    *B(o + 262) = 1; *B(o + 7) = 1; *B(o + 640) = 0; *B(o + 502) = 1;
    call2_moves219(c, o, 7, f_0886CA2C, 0x089441B8u);
    call1_moves219(c, o, f_08837098, 0x089441C0u);
    call2_moves219(c, o, by_str_moves219(o, 0x31), f_088616EC, 0x089441D4u);
    call1_moves219(c, o, f_08944300, 0x089441DCu);
    leave_moves219(c, sv);
}

/* (fighter): +696 cleared, +7 on, +123 / +262 cleared, the meter by strength + 6, 0x08837098 and move 3
   + strength. */
SFA_FUNC(0895D0AC, special_start_3_m6) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves219(c, o, sv);
    uint32_t st = *B(o + 7);
    *B(o + 696) = 0; *B(o + 7) = (uint8_t)(st + 1);
    int32_t s = S8(o + 194);
    *B(o + 123) = 0; *B(o + 262) = 0;
    call2_moves219(c, o, (uint32_t)(s + 6), f_0886CA2C, 0x0895D0E4u);
    call1_moves219(c, o, f_08837098, 0x0895D0ECu);
    call2_moves219(c, o, by_str_moves219(o, 3), f_088616EC, 0x0895D100u);
    leave_moves219(c, sv);
}

/* (fighter): +7 on, +0x33C cleared, +262 / +73 = 1, the meter by 5 unless +540, 0x08837098 and move
   7. */
SFA_FUNC(08919928, special_start_7_air) {
    gaddr o = ARG(0); uint32_t sv[2];
    uint32_t st = *B(o + 7);
    *B(o + 7) = (uint8_t)(st + 1);
    *B(o + 0x33C) = 0; *B(o + 262) = 1;
    int32_t k = S8(o + 540);
    *B(o + 73) = 1;
    enter_moves219(c, o, sv);
    if (k == 0) call2_moves219(c, o, 5, f_0886CA2C, 0x0891996Cu);
    call1_moves219(c, o, f_08837098, 0x08919974u);
    call2_moves219(c, o, 7, f_088616EC, 0x08919980u);
    leave_moves219(c, sv);
}



void f_08821368(Cpu *c);
void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D560(Cpu *c);
void f_0887CC68(Cpu *c);
void f_08939BF4(Cpu *c);
void f_0898C640(Cpu *c);

static void call1_moves221(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves221(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves221(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves221(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static uint32_t by_str_moves221(gaddr o, uint32_t base) { return (uint32_t)(S8(o + 194) + (int32_t)base) & 0xFFFF; }

static void step_on_moves221(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* The super's tail: 0x0887CC68, 144 meter spent at the rate, 0x088370D8 and move `mv`. */
static void super_tail(Cpu *c, gaddr o, uint32_t mv, const uint32_t b[4]) {
    call1_moves221(c, o, f_0887CC68, b[0]);
    call2_moves221(c, o, 0xFFFFFF70u, f_0886D560, b[1]);
    call1_moves221(c, o, f_088370D8, b[2]);
    call2_moves221(c, o, mv, f_088616EC, b[3]);
}

/* (fighter): +7 on, +262 = 1, the meter by strength + 3, 0x08837098 and move 0x10 (stance 1) or 0x11 +
   strength. */
static void special_stance(Cpu *c, const uint32_t b[3]) {
    gaddr o = ARG(0);
    uint32_t ra = c->r[31], s0 = c->r[16], s1 = c->r[17];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0; c->r[16] = o;
    step_on_moves221(o);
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

/* (fighter): a super: +7 on, guard (+78) its facing, +235 cleared, then move 0x29. */
SFA_FUNC(08912170, super_start_29) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves221(c, o, sv);
    uint32_t st = *B(o + 7), f = *B(o + 11);
    *B(o + 7) = (uint8_t)(st + 1); *B(o + 78) = (uint8_t)f; *B(o + 235) = 0;
    static const uint32_t b[4] = { 0x089121A0u, 0x089121ACu, 0x089121B4u, 0x089121C0u };
    super_tail(c, o, 0x29, b);
    leave_moves221(c, sv);
}

/* (fighter): +7 on, +262 = 1, +0x3C0 and y speeds cleared, the meter by 3, 0x08837098, 0x08939BF4 and
   move 0xC + strength. */
SFA_FUNC(08935A94, special_start_c_3c0) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves221(c, o, sv);
    step_on_moves221(o); *B(o + 262) = 1;
    *B(o + 0x3C0) = 0; *W(o + 108) = 0; *W(o + 100) = 0;
    call2_moves221(c, o, 3, f_0886CA2C, 0x08935AD4u);
    call1_moves221(c, o, f_08837098, 0x08935ADCu);
    call1_moves221(c, o, f_08939BF4, 0x08935AE4u);
    call2_moves221(c, o, by_str_moves221(o, 0xC), f_088616EC, 0x08935AF8u);
    leave_moves221(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by strength + 7, 0x08837098, x 6.0 toward the facing and move
   0xB + strength. */
SFA_FUNC(089A6780, special_dash_b) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves221(c, o, sv);
    step_on_moves221(o);
    int32_t s = S8(o + 194);
    *B(o + 262) = 1;
    call2_moves221(c, o, (uint32_t)(s + 7), f_0886CA2C, 0x089A67B4u);
    call1_moves221(c, o, f_08837098, 0x089A67BCu);
    uint32_t v = *B(o + 11) != 0 ? 0x60000u : 0xFFFA0000u;
    int32_t s2 = S8(o + 194);
    *W(o + 96) = v;
    call2_moves221(c, o, (uint32_t)(s2 + 0xB) & 0xFFFF, f_088616EC, 0x089A67E4u);
    leave_moves221(c, sv);
}

/* (fighter): +7 on, +262 = 1, +840 cleared, the meter by 3, 0x08837098, +82 a random 0 - 15, 0x0898C640
   and move 0x12 + strength. */
SFA_FUNC(0898AB7C, special_start_random_12) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves221(c, o, sv);
    step_on_moves221(o); *B(o + 262) = 1; *W(o + 840) = 0;
    call2_moves221(c, o, 3, f_0886CA2C, 0x0898ABB0u);
    call1_moves221(c, o, f_08837098, 0x0898ABB8u);
    c->r[31] = 0x0898ABC0u; f_08821368(c);
    *H(o + 82) = (uint16_t)(c->r[2] & 0xF);
    call1_moves221(c, o, f_0898C640, 0x0898ABD0u);
    call2_moves221(c, o, by_str_moves221(o, 0x12), f_088616EC, 0x0898ABE4u);
    leave_moves221(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by 3 (1 with +836), 0x08837098 and move 0x1E + strength. */
SFA_FUNC(0898B194, special_start_1e) {
    gaddr o = ARG(0); uint32_t sv[2];
    step_on_moves221(o);
    uint32_t k = *W(o + 836);
    *B(o + 262) = 1;
    enter_moves221(c, o, sv);
    if (k == 0) call2_moves221(c, o, 3, f_0886CA2C, 0x0898B1CCu);
    else call2_moves221(c, o, 1, f_0886CA2C, 0x0898B1E0u);
    call1_moves221(c, o, f_08837098, 0x0898B1E8u);
    call2_moves221(c, o, by_str_moves221(o, 0x1E), f_088616EC, 0x0898B1FCu);
    leave_moves221(c, sv);
}

SFA_FUNC(089639D8, special_stance_b) {
    static const uint32_t b[3] = { 0x08963A10u, 0x08963A18u, 0x08963A40u };
    special_stance(c, b);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D34F4(Cpu *c);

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

static void speeds4_moves225(gaddr o, gaddr e) {
    *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4); *W(o + 100) = *W(e + 8); *W(o + 108) = *W(e + 12);
}

/* (fighter): step 8, +235 / +262 = 1, the meter by 1, 0x08837098, a hop (y 3.5 / -0.5, x by strength
   from 0x08A901E8 toward the facing) and move 0x36. */
SFA_FUNC(0897683C, special_hop_36) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves225(c, o, sv);
    *B(o + 7) = 8; *B(o + 235) = 1; *B(o + 262) = 1;
    call2_moves225(c, o, 1, f_0886CA2C, 0x0897686Cu);
    call1_moves225(c, o, f_08837098, 0x08976874u);
    int32_t s = S8(o + 194);
    *W(o + 100) = 0x38000; *W(o + 108) = 0xFFFF8000u; *W(o + 104) = 0;
    uint32_t v = *W(0x08A901E8u + ((uint32_t)s << 2));
    uint32_t f = *B(o + 11);
    *W(o + 96) = v;
    if (f == 0) *W(o + 96) = 0u - *W(o + 96);
    call2_moves225(c, o, 0x36, f_088616EC, 0x089768C8u);
    leave_moves225(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by 9, 0x08837098, x 1.5 toward the facing, y by strength
   (0x08A4BA08), fall -0.47 and move 0xB + strength. */
SFA_FUNC(088FDC58, special_jump_b) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves225(c, o, sv);
    step_on_moves225(o); *B(o + 262) = 1;
    call2_moves225(c, o, 9, f_0886CA2C, 0x088FDC88u);
    call1_moves225(c, o, f_08837098, 0x088FDC90u);
    *W(o + 96) = *B(o + 11) == 0 ? 0xFFFE8000u : 0x18000u;
    int32_t s = S8(o + 194);
    *W(o + 108) = 0xFFFF8800u;
    *W(o + 100) = *W(0x08A4BA08u + ((uint32_t)s << 2));
    call2_moves225(c, o, (uint32_t)(s + 0xB) & 0xFFFF, f_088616EC, 0x088FDCE8u);
    leave_moves225(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by 5, 0x08837098, +502 = 1 with +80, the four speeds by strength
   (0x08A5AD9C) and move 7. */
SFA_FUNC(089105F0, special_speeds_7) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3(c, o, sv);
    uint32_t st = *B(o + 7);
    c->r[17] = 1;
    *B(o + 7) = (uint8_t)(st + 1); *B(o + 262) = 1;
    call2_moves225(c, o, 5, f_0886CA2C, 0x08910624u);
    call1_moves225(c, o, f_08837098, 0x0891062Cu);
    if (S8(o + 80) != 0) *B(o + 502) = 1;
    speeds4_moves225(o, 0x08A5AD9Cu + ((uint32_t)S8(o + 194) << 4));
    call2_moves225(c, o, 7, f_088616EC, 0x0891067Cu);
    leave3(c, sv);
}

/* (character): +7 on, x 6.0 / 12.0 / 12.0 by strength (no brake), the meter by 4, 0x08837098, move 0xC +
   strength and +262 = 1. */
SFA_FUNC(089B5DC0, part_dash_c) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves225(c, o, sv);
    uint32_t st = *B(o + 7);
    int32_t s = S8(o + 194);
    *B(o + 7) = (uint8_t)(st + 1);
    if (s == 0) *W(o + 96) = 0x60000;
    else if (s == 1 || s == 2) *W(o + 96) = 0xC0000;
    *W(o + 104) = 0;
    call2_moves225(c, o, 4, f_088D34F4, 0x089B5E30u);
    call1_moves225(c, o, f_08837098, 0x089B5E38u);
    call2_moves225(c, o, (uint32_t)(S8(o + 194) + 0xC), f_088616EC, 0x089B5E48u);
    *B(o + 262) = 1;
    leave_moves225(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by 6, 0x08837098, no brake, fall -1.625, x (toward the facing)
   and y by strength (0x08A6A488) and move 8 + strength. */
SFA_FUNC(08926E80, special_jump_8) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves225(c, o, sv);
    step_on_moves225(o); *B(o + 262) = 1;
    call2_moves225(c, o, 6, f_0886CA2C, 0x08926EB0u);
    call1_moves225(c, o, f_08837098, 0x08926EB8u);
    int32_t s = S8(o + 194);
    *W(o + 104) = 0; *W(o + 108) = 0xFFFE6000u;
    gaddr e = 0x08A6A488u + ((uint32_t)s << 3);
    uint32_t v = *W(e);
    *W(o + 96) = *B(o + 11) != 0 ? v : 0u - v;
    *W(o + 100) = *W(e + 4);
    call2_moves225(c, o, (uint32_t)(s + 8) & 0xFFFF, f_088616EC, 0x08926F18u);
    leave_moves225(c, sv);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);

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

static void enter3_moves226(Cpu *c, gaddr o, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = o;
}

static void leave3_moves226(Cpu *c, const uint32_t sv[3]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20;
}

static void step_on_moves226(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* (fighter): +7 on, +262 = 1, the meter by strength + 5, 0x08837098, +20 cleared, a jump (y 4.0 /
   -0.375, +73 = 1, x by strength from 0x08A8A908 toward the facing) and move 7. */
SFA_FUNC(08963CD8, special_jump_7_c) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3_moves226(c, o, sv);
    step_on_moves226(o);
    int32_t s = S8(o + 194);
    c->r[17] = 1;
    *B(o + 262) = 1;
    call2_moves226(c, o, (uint32_t)(s + 5), f_0886CA2C, 0x08963D10u);
    call1_moves226(c, o, f_08837098, 0x08963D18u);
    *H(o + 20) = 0;
    int32_t s2 = S8(o + 194);
    *W(o + 100) = 0x40000; *B(o + 73) = 1; *W(o + 108) = 0xFFFFA000u;
    uint32_t v = *W(0x08A8A908u + ((uint32_t)s2 << 2));
    *W(o + 96) = *B(o + 11) != 0 ? v : 0u - v;
    call2_moves226(c, o, 7, f_088616EC, 0x08963D6Cu);
    leave3_moves226(c, sv);
}

/* (fighter): step 1, +262 = 1, the meter by strength + 5, 0x08837098, the four speeds by strength
   (0x08A51508: x, x brake, y, fall), +73 = 1 and move 0x29 + 2 x strength. */
SFA_FUNC(08902A60, special_air_29_2k) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3_moves226(c, o, sv);
    *B(o + 7) = 1;
    int32_t s = S8(o + 194);
    c->r[17] = 1;
    *B(o + 262) = 1;
    call2_moves226(c, o, (uint32_t)(s + 5), f_0886CA2C, 0x08902A94u);
    call1_moves226(c, o, f_08837098, 0x08902A9Cu);
    int32_t s2 = S8(o + 194);
    gaddr e = 0x08A51508u + ((uint32_t)s2 << 4);
    *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4); *W(o + 100) = *W(e + 8); *W(o + 108) = *W(e + 12);
    *B(o + 73) = 1;
    call2_moves226(c, o, (uint32_t)((s2 << 1) + 0x29) & 0xFFFF, f_088616EC, 0x08902AF8u);
    leave3_moves226(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by 7, 0x08837098, brake -0.5, fall -0.375, x / y by strength
   (0x08A6A40C) and move 0xE + strength (0x2C with +820, which is cleared). */
SFA_FUNC(089266C0, special_jump_e_or_2c) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves226(c, o, sv);
    step_on_moves226(o); *B(o + 262) = 1;
    call2_moves226(c, o, 7, f_0886CA2C, 0x089266F0u);
    call1_moves226(c, o, f_08837098, 0x089266F8u);
    int32_t s = S8(o + 194);
    *W(o + 104) = 0xFFFF8000u; *W(o + 108) = 0xFFFFA000u;
    gaddr e = 0x08A6A40Cu + ((uint32_t)s << 3);
    uint32_t k = *W(o + 820);
    *W(o + 96) = *W(e); *W(o + 100) = *W(e + 4);
    uint32_t n;
    if (k != 0) { n = (uint32_t)(s + 0x2C) & 0xFFFF; *W(o + 820) = 0; }
    else n = (uint32_t)(s + 0xE) & 0xFFFF;
    call2_moves226(c, o, n, f_088616EC, 0x0892675Cu);
    leave_moves226(c, sv);
}

/* (fighter): +262 = 1, step 1, the meter by 9, 0x08837098, brake -0.5, fall -0.375, x / y by strength
   (0x08A45484, or 0x08A4549C with no choice made) and move 5 + strength. */
SFA_FUNC(088F3464, special_jump_5) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves226(c, o, sv);
    *B(o + 262) = 1; *B(o + 7) = 1;
    call2_moves226(c, o, 9, f_0886CA2C, 0x088F348Cu);
    call1_moves226(c, o, f_08837098, 0x088F3494u);
    int32_t s = S8(o + 194);
    *W(o + 104) = 0xFFFF8000u; *W(o + 108) = 0xFFFFA000u;
    gaddr tab = S8(o + 386) < 0 ? 0x08A4549Cu : 0x08A45484u;
    gaddr e = tab + ((uint32_t)s << 3);
    *W(o + 96) = *W(e); *W(o + 100) = *W(e + 4);
    call2_moves226(c, o, (uint32_t)(s + 5) & 0xFFFF, f_088616EC, 0x088F3504u);
    leave_moves226(c, sv);
}

/* (fighter): +656 cleared, +7 on, the meter by 5, 0x08837098, +73 / +262 = 1, y 2.0 / -0.1875 and x 5.0
   + 1 per level toward the facing (brake 1/8) into move 5 + strength. */
SFA_FUNC(08921104, special_jump_5_b) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves226(c, o, sv);
    uint32_t st = *B(o + 7);
    *B(o + 656) = 0; *B(o + 7) = (uint8_t)(st + 1);
    call2_moves226(c, o, 5, f_0886CA2C, 0x08921130u);
    call1_moves226(c, o, f_08837098, 0x08921138u);
    *B(o + 73) = 1; *B(o + 262) = 1;
    int32_t s = S8(o + 194);
    *W(o + 100) = 0x20000;
    uint32_t k = (uint32_t)s << 16;
    *W(o + 108) = 0xFFFFD000u;
    if (*B(o + 11) != 0) { *W(o + 96) = k + 0x50000; *W(o + 104) = 0xFFFFE000u; }
    else { *W(o + 96) = 0xFFFB0000u - k; *W(o + 104) = 0x2000; }
    call2_moves226(c, o, (uint32_t)(s + 5) & 0xFFFF, f_088616EC, 0x089211A4u);
    leave_moves226(c, sv);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D2DB4(Cpu *c);
void f_088D3180(Cpu *c);
void f_088D34F4(Cpu *c);
void f_089A0454(Cpu *c);
void f_089A04A4(Cpu *c);
void f_089B7590(Cpu *c);

static void call1_moves229(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves229(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves229(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves229(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void enter3_moves229(Cpu *c, gaddr o, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = o;
}

static void leave3_moves229(Cpu *c, const uint32_t sv[3]) {
    c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20;
}

static void step_on_moves229(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* (fighter): +7 on, +262 = 1, the meter by 6, 0x08837098, the four speeds from 0x08A8B8E8 by the
   strength's entry in 0x08A8B8E4, and move 0x29 + strength. */
SFA_FUNC(08968A74, special_speeds_entry_29) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves229(c, o, sv);
    step_on_moves229(o); *B(o + 262) = 1;
    call2_moves229(c, o, 6, f_0886CA2C, 0x08968AA4u);
    call1_moves229(c, o, f_08837098, 0x08968AACu);
    int32_t s = S8(o + 194);
    gaddr ent = 0x08A8B8E4u + (uint32_t)s, base = 0x08A8B8E8u;
    *W(o + 96) = *W(base + ((uint32_t)*B(ent) << 2));
    *W(o + 104) = *W(base + ((uint32_t)*B(ent) << 2) + 4);
    *W(o + 100) = *W(base + ((uint32_t)*B(ent) << 2) + 8);
    *W(o + 108) = *W(base + ((uint32_t)*B(ent) << 2) + 12);
    call2_moves229(c, o, (uint32_t)(s + 0x29) & 0xFFFF, f_088616EC, 0x08968B24u);
    leave_moves229(c, sv);
}

/* (character): +7 on, the meter by 4, 0x08837098, a hop (x 1.5, y 3.0 / 3.5 / 4.0 by strength, fall
   -0.125), 0x088D3180, move 0x35 + strength and +262 = 1. */
SFA_FUNC(089C935C, part_hop_35) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves229(c, o, sv);
    step_on_moves229(o);
    call2_moves229(c, o, 4, f_088D34F4, 0x089C9380u);
    call1_moves229(c, o, f_08837098, 0x089C9388u);
    int32_t s = S8(o + 194);
    if (s == 0) *W(o + 100) = 0x30000;
    else if (s == 1) *W(o + 100) = 0x38000;
    else if (s == 2) *W(o + 100) = 0x40000;
    *W(o + 96) = 0x18000; *W(o + 104) = 0; *W(o + 108) = 0xFFFFE000u;
    call1_moves229(c, o, f_088D3180, 0x089C93F4u);
    call2_moves229(c, o, (uint32_t)(S8(o + 194) + 0x35), f_088616EC, 0x089C9404u);
    *B(o + 262) = 1;
    leave_moves229(c, sv);
}

/* (character): with a guard step 14 and a brake of 0.5 toward the facing into move 0x3E; else +7 on, the
   meter by 4, 0x08837098, +82 = 60, x 8.0 toward the facing, move 0xB and 0x088D2DB4; +262 = 1. */
SFA_FUNC(089BA034, part_guard_or_dash) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves229(c, o, sv);
    if (S8(o + 78) != 0) {
        *B(o + 7) = 0xE;
        uint32_t f = *B(o + 11);
        *W(o + 104) = 0x8000;
        if (f == 0) *W(o + 104) = 0u - *W(o + 104);
        call2_moves229(c, o, 0x3E, f_088616EC, 0x089BA07Cu);
    } else {
        step_on_moves229(o);
        call2_moves229(c, o, 4, f_088D34F4, 0x089BA09Cu);
        call1_moves229(c, o, f_08837098, 0x089BA0A4u);
        *H(o + 82) = 0x3C; *W(o + 96) = 0x80000;
        uint32_t f = *B(o + 11);
        *W(o + 104) = 0;
        if (f == 0) *W(o + 96) = 0u - *W(o + 96);
        call2_moves229(c, o, 0xB, f_088616EC, 0x089BA0D8u);
        call1_moves229(c, o, f_088D2DB4, 0x089BA0E0u);
    }
    *B(o + 262) = 1;
    leave_moves229(c, sv);
}

/* (fighter): +7 on, +262 = 1, the meter by 9, 0x08837098, x by strength (0x08A5FF44), the mark (+0x334)
   ahead by 0x08A5FF50, brake -0.75, move 5 + strength and +656 = +76 / 2. */
SFA_FUNC(08915420, special_mark_5) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves229(c, o, sv);
    step_on_moves229(o); *B(o + 262) = 1;
    call2_moves229(c, o, 9, f_0886CA2C, 0x08915450u);
    call1_moves229(c, o, f_08837098, 0x08915458u);
    int32_t s = S8(o + 194);
    *W(o + 96) = *W(0x08A5FF44u + ((uint32_t)s << 2));
    uint32_t f = *B(o + 11);
    int32_t x = S16(o + 18);
    int32_t d = S16(0x08A5FF50u + (uint32_t)(s + s));
    *H(o + 0x334) = (uint16_t)(f != 0 ? x + d : x - d);
    *W(o + 104) = 0xFFFF4000u;
    call2_moves229(c, o, (uint32_t)(S8(o + 194) + 5) & 0xFFFF, f_088616EC, 0x089154CCu);
    *B(o + 656) = (uint8_t)(S8(o + 76) >> 1);
    leave_moves229(c, sv);
}

/* (character): +7 on, +828 = strength + 1, a creep by strength (0 / 1.0 / 1.5, no brake), +310 = 1
   unless the opponent's +375 is below 18, the meter by 4, 0x08837098, move `strength`, 0x089B7590 and
   +262 = 1. */
SFA_FUNC(089B5938, part_creep) {
    gaddr o = ARG(0); uint32_t sv[3];
    enter3_moves229(c, o, sv);
    gaddr opp = *W(o + 92);
    uint32_t st = *B(o + 7);
    int32_t s = S8(o + 194);
    *B(o + 7) = (uint8_t)(st + 1);
    *W(o + 828) = (uint32_t)(s + 1);
    c->r[17] = 1;
    if (s == 0) *W(o + 96) = 0;
    else if (s == 1) *W(o + 96) = 0x10000;
    else if (s == 2) *W(o + 96) = 0x18000;
    *W(o + 104) = 0;
    if (!(S8(opp + 375) < 18)) *B(o + 310) = 1;
    call2_moves229(c, o, 4, f_088D34F4, 0x089B59D0u);
    call1_moves229(c, o, f_08837098, 0x089B59D8u);
    call2_moves229(c, o, (uint32_t)(int32_t)S8(o + 194), f_088616EC, 0x089B59E4u);
    call1_moves229(c, o, f_089B7590, 0x089B59ECu);
    *B(o + 262) = 1;
    leave3_moves229(c, sv);
}

/* (fighter): +7 on, +262 = 1, the record (+0x334) cleared and +0x388 copied to +0x378, +895 = 1, +82 =
   1, the meter by 3, 0x08837098, 0x089A0454, 0x089A04A4 and move 0xF + strength. */
SFA_FUNC(0899FF98, special_record_f) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves229(c, o, sv);
    step_on_moves229(o); *B(o + 262) = 1;
    gaddr p = o + 0x334;
    *B(p + 5) = 0; *H(p) = 0; *B(p + 4) = 0;
    for (int i = 0; i < 8; i++) *B(o + 0x378 + i) = *B(o + 0x388 + i);
    *B(o + 895) = 1; *H(o + 82) = 1;
    call2_moves229(c, o, 3, f_0886CA2C, 0x089A002Cu);
    call1_moves229(c, o, f_08837098, 0x089A0034u);
    call1_moves229(c, o, f_089A0454, 0x089A003Cu);
    call1_moves229(c, o, f_089A04A4, 0x089A0044u);
    call2_moves229(c, o, (uint32_t)(S8(o + 194) + 0xF) & 0xFFFF, f_088616EC, 0x089A0058u);
    leave_moves229(c, sv);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);

static void call1_moves230(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves230(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves230(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves230(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void step_on_moves230(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

/* (fighter): +7 on, +262 = 1, +502 = 1 with +540 (else cleared and the meter by 6), 0x08837098, y still,
   x / brake by strength (0x08A644B8, negated facing right), +82 from 0x08A644B4 and move 0x10 +
   strength. */
SFA_FUNC(0891B728, special_dash_10) {
    gaddr o = ARG(0); uint32_t sv[2];
    step_on_moves230(o); *B(o + 262) = 1;
    int32_t k = S8(o + 540);
    *B(o + 502) = 1;
    enter_moves230(c, o, sv);
    if (k == 0) { *B(o + 502) = 0; call2_moves230(c, o, 6, f_0886CA2C, 0x0891B768u); }
    call1_moves230(c, o, f_08837098, 0x0891B770u);
    int32_t s = S8(o + 194);
    *W(o + 108) = 0; *W(o + 100) = 0;
    gaddr e = 0x08A644B8u + ((uint32_t)s << 3);
    uint32_t f = *B(o + 11);
    *W(o + 96) = *W(e); *W(o + 104) = *W(e + 4);
    if (f != 0) { *W(o + 96) = 0u - *W(o + 96); *W(o + 104) = 0u - *W(o + 104); }
    *H(o + 82) = (uint16_t)S8(0x08A644B4u + (uint32_t)s);
    call2_moves230(c, o, (uint32_t)(s + 0x10) & 0xFFFF, f_088616EC, 0x0891B7ECu);
    leave_moves230(c, sv);
}

/* (fighter): +7 on, the meter by 9, 0x08837098, +262 = 1, y's low half from 0x08AA3C5C by strength, the
   fall's low half 0x40, x 8.0, +83 = -1, +696 cleared and the move by stance (0x08AA3C62, 0x08AA3C6A
   with no choice made) + strength. */
SFA_FUNC(089B1244, special_by_stance) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves230(c, o, sv);
    step_on_moves230(o);
    call2_moves230(c, o, 9, f_0886CA2C, 0x089B1268u);
    call1_moves230(c, o, f_08837098, 0x089B1270u);
    int32_t s = S8(o + 194);
    *B(o + 262) = 1;
    *H(o + 0x64) = (uint16_t)S16(0x08AA3C5Cu + (uint32_t)(s + s));
    *H(o + 0x6C) = 0x40;
    *W(o + 96) = 0x80000; *W(o + 104) = 0;
    *B(o + 0x53) = 0xFF;
    int32_t k = S8(o + 386);
    *B(o + 696) = 0;
    int32_t st = S8(o + 236);
    int32_t s2 = S8(o + 194);
    if (k < 0) call2_moves230(c, o, (*H(0x08AA3C6Au + (uint32_t)(st + st)) + (uint32_t)s2) & 0xFFFF, f_088616EC, 0x089B12F8u);
    else call2_moves230(c, o, (*H(0x08AA3C62u + (uint32_t)(st + st)) + (uint32_t)s2) & 0xFFFF, f_088616EC, 0x089B1320u);
    leave_moves230(c, sv);
}



void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);
void f_089B7590(Cpu *c);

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

/* +7 on, the gain, 0x088370D8 and move strength + `base`. */
static void gain_by_s(Cpu *c, int32_t base, const uint32_t b[3]) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    step_on_moves232(o);
    gain(c, o, b[0]); a70(c, o, b[1]);
    move(c, o, by_s(o, base, 0), b[2]);
    leave_moves232(c, sv);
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

/* +7 on, 0x0887D144, the gain, 0x088370D8 and move `n`. */
static void k_gain_n(Cpu *c, uint32_t n, const uint32_t b[4]) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    step_on_moves232(o);
    k144(c, o, b[0]); gain(c, o, b[1]); a70(c, o, b[2]);
    move(c, o, n, b[3]);
    leave_moves232(c, sv);
}

/* +7 on, the gain, 0x088370D8, 0x0887D144 and move `n`. */
static void gain_k_n(Cpu *c, uint32_t n, const uint32_t b[4]) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    step_on_moves232(o);
    gain(c, o, b[0]); a70(c, o, b[1]); k144(c, o, b[2]);
    move(c, o, n, b[3]);
    leave_moves232(c, sv);
}

SFA_FUNC(089BBA58, start_gain_31) { static const uint32_t b[3] = { 0x089BBA78u, 0x089BBA80u, 0x089BBA90u }; gain_by_s(c, 0x31, b); }

SFA_FUNC(089C1EEC, start_gain_16) { static const uint32_t b[3] = { 0x089C1F0Cu, 0x089C1F14u, 0x089C1F24u }; gain_by_s(c, 0x16, b); }

SFA_FUNC(088FDFC4, start_k_gain_f) {
    static const uint32_t b[4] = { 0x088FDFE4u, 0x088FDFECu, 0x088FDFF4u, 0x088FE008u }; k_gain_by_s(c, 0xF, b);
}

SFA_FUNC(08964330, start_k_gain_27b) {
    static const uint32_t b[4] = { 0x08964350u, 0x08964358u, 0x08964360u, 0x08964374u }; k_gain_by_s(c, 0x27, b);
}

SFA_FUNC(0899BD9C, start_k_gain_17) {
    static const uint32_t b[4] = { 0x0899BDBCu, 0x0899BDC4u, 0x0899BDCCu, 0x0899BDE0u }; k_gain_by_s(c, 0x17, b);
}

SFA_FUNC(0899C200, start_k_gain_14) {
    static const uint32_t b[4] = { 0x0899C220u, 0x0899C228u, 0x0899C230u, 0x0899C244u }; k_gain_by_s(c, 0x14, b);
}

/* +7 on, the gain, 0x088370D8, 0x0887D144 and move strength + 0xF (16 bits). */
SFA_FUNC(089A4468, start_gain_k_f) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    step_on_moves232(o);
    gain(c, o, 0x089A4488u); a70(c, o, 0x089A4490u); k144(c, o, 0x089A4498u);
    move(c, o, by_s(o, 0xF, 1), 0x089A44ACu);
    leave_moves232(c, sv);
}

SFA_FUNC(08977080, start_k_gain_40) {
    static const uint32_t b[4] = { 0x089770A0u, 0x089770A8u, 0x089770B0u, 0x089770BCu }; k_gain_n(c, 0x40, b);
}

SFA_FUNC(089A47A4, start_gain_k_21) {
    static const uint32_t b[4] = { 0x089A47C4u, 0x089A47CCu, 0x089A47D4u, 0x089A47E0u }; gain_k_n(c, 0x21, b);
}

/* step 1, 0x0887D144, the gain, 0x088370D8 and move 0x30. */
SFA_FUNC(088F4D08, start_k_gain_30) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    *B(o + 7) = 1;
    k144(c, o, 0x088F4D28u); gain(c, o, 0x088F4D30u); a70(c, o, 0x088F4D38u);
    move(c, o, 0x30, 0x088F4D44u);
    leave_moves232(c, sv);
}

/* +7 on, the gain, 0x088370D8, 0x0887D144 and move 0x2F. */
SFA_FUNC(08936BBC, start_gain_k_2f) {
    static const uint32_t b[4] = { 0x08936BDCu, 0x08936BE4u, 0x08936BECu, 0x08936BF8u }; gain_k_n(c, 0x2F, b);
}

/* +7 on, the gain, 0x088370D8, move strength + 0x23 and 0x089B7590. */
SFA_FUNC(089B689C, start_gain_23_7590) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    step_on_moves232(o);
    gain(c, o, 0x089B68BCu); a70(c, o, 0x089B68C4u);
    move(c, o, by_s(o, 0x23, 0), 0x089B68D4u);
    call1_moves232(c, o, f_089B7590, 0x089B68DCu);
    leave_moves232(c, sv);
}

/* +7 on, strength 2, the gain, 0x088370D8 and move 0x1C. */
SFA_FUNC(089C2190, start_gain_s2_1c) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    step_on_moves232(o); *B(o + 194) = 2;
    gain(c, o, 0x089C21BCu); a70(c, o, 0x089C21C4u);
    move(c, o, 0x1C, 0x089C21D0u);
    leave_moves232(c, sv);
}

/* step 1, +82 = 0x36, 0x0887D144, the gain, 0x088370D8 and move 0x1F. */
SFA_FUNC(088F8E9C, start_k_gain_1f) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    *B(o + 7) = 1; *H(o + 82) = 0x36;
    k144(c, o, 0x088F8EC4u); gain(c, o, 0x088F8ECCu); a70(c, o, 0x088F8ED4u);
    move(c, o, 0x1F, 0x088F8EE0u);
    leave_moves232(c, sv);
}

/* step 1, the gain, 0x088370D8, 0x0887D144, +1146 = 1 and move 0x22. */
SFA_FUNC(08903ECC, start_gain_k_22) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    *B(o + 7) = 1;
    gain(c, o, 0x08903EECu); a70(c, o, 0x08903EF4u); k144(c, o, 0x08903EFCu);
    *B(o + 1146) = 1;
    move(c, o, 0x22, 0x08903F10u);
    leave_moves232(c, sv);
}

/* +7 on, +123 cleared, the gain, 0x088370D8, 0x0887D144 and move 0x26. */
SFA_FUNC(089A4AF0, start_gain_k_26) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    *B(o + 123) = 0; step_on_moves232(o);
    gain(c, o, 0x089A4B18u); a70(c, o, 0x089A4B20u); k144(c, o, 0x089A4B28u);
    move(c, o, 0x26, 0x089A4B34u);
    leave_moves232(c, sv);
}

/* +7 on, +82 = 0x32, 0x0887D144, the gain, 0x088370D8 and move 0x1C. */
SFA_FUNC(08931260, start_k_gain_1c) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_moves232(c, o, sv);
    step_on_moves232(o); *H(o + 82) = 0x32;
    k144(c, o, 0x0893128Cu); gain(c, o, 0x08931294u); a70(c, o, 0x0893129Cu);
    move(c, o, 0x1C, 0x089312A8u);
    leave_moves232(c, sv);
}



#define BACKS(...) static const uint32_t b[] = { __VA_ARGS__ }

void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);
void f_0892B188(Cpu *c);

/* 0x0887D144 first (K_FIRST) or last around the meter by distance and 0x088370D8; b[0..2] are their
   return addresses */
enum { K_FIRST = 1, K_LAST = 0 };

static void call1_moves233(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves233(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves233(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void step_on_moves233(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

static void gain3(Cpu *c, gaddr o, int order, const uint32_t b[3]) {
    if (order == K_FIRST) {
        call1_moves233(c, o, f_0887D144, b[0]); call1_moves233(c, o, f_0886D468, b[1]); call1_moves233(c, o, f_088370D8, b[2]);
    } else {
        call1_moves233(c, o, f_0886D468, b[0]); call1_moves233(c, o, f_088370D8, b[1]); call1_moves233(c, o, f_0887D144, b[2]);
    }
}

static void move_moves233(Cpu *c, gaddr o, uint32_t n, uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; f_088616EC(c);
}

static uint32_t s1(gaddr o, int32_t base) { return (uint32_t)(S8(o + 194) + base) & 0xFFFF; }

static uint32_t s2(gaddr o, int32_t base) { return (uint32_t)(S8(o + 194) * 2 + base) & 0xFFFF; }

/* +7 on, +696 cleared, +543 = 2, 0x0887D144 first and move_moves233 strength + 0x21. */
static void start_696_543_21(Cpu *c, const uint32_t b[4]) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o); *B(o + 696) = 0; *B(o + 543) = 2;
    gain3(c, o, K_FIRST, b); move_moves233(c, o, s1(o, 0x21), b[3]);
    leave_moves233(c, sv);
}

/* step 1, +543 = 2, x 8.0 with brake -0.5, 0x0887D144 first and move_moves233 strength + `base`. */
static void start_dash8(Cpu *c, int32_t base, const uint32_t b[4]) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    *B(o + 7) = 1; *B(o + 543) = 2;
    *W(o + 96) = 0x80000; *W(o + 104) = 0xFFFF8000u;
    gain3(c, o, K_FIRST, b); move_moves233(c, o, s1(o, base), b[3]);
    leave_moves233(c, sv);
}

/* +7 on, +543 = 2, then 0x0887D144 first and move_moves233 0x1D. */
SFA_FUNC(08969710, start_543_1d) {
    BACKS(0x0896973Cu, 0x08969744u, 0x0896974Cu, 0x08969758u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o); *B(o + 543) = 2;
    gain3(c, o, K_FIRST, b); move_moves233(c, o, 0x1D, b[3]);
    leave_moves233(c, sv);
}

/* step 1, 0x0887D144 first and move_moves233 2 x strength + 0x19. */
SFA_FUNC(089A7AEC, start_2s_19) {
    BACKS(0x089A7B0Cu, 0x089A7B14u, 0x089A7B1Cu, 0x089A7B34u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    *B(o + 7) = 1;
    gain3(c, o, K_FIRST, b); move_moves233(c, o, s2(o, 0x19), b[3]);
    leave_moves233(c, sv);
}

/* step 1, 0x0892B188, 0x0887D144 last and move_moves233 strength + 0x15. */
SFA_FUNC(0892C26C, start_b188_15) {
    BACKS(0x0892C294u, 0x0892C29Cu, 0x0892C2A4u, 0x0892C2B8u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    *B(o + 7) = 1;
    call1_moves233(c, o, f_0892B188, 0x0892C28Cu);
    gain3(c, o, K_LAST, b); move_moves233(c, o, s1(o, 0x15), b[3]);
    leave_moves233(c, sv);
}

/* +310 / +696 = 1, step 1, 0x0887D144 first and move_moves233 strength + 0x21. */
SFA_FUNC(089318B8, start_310_21) {
    BACKS(0x089318E0u, 0x089318E8u, 0x089318F0u, 0x08931904u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    *B(o + 310) = 1; *B(o + 696) = 1; *B(o + 7) = 1;
    gain3(c, o, K_FIRST, b); move_moves233(c, o, s1(o, 0x21), b[3]);
    leave_moves233(c, sv);
}

/* +7 on, +952 / +932 cleared, 0x0887D144 last and move_moves233 0x32. */
SFA_FUNC(08936E8C, start_clear_32) {
    BACKS(0x08936EBCu, 0x08936EC4u, 0x08936ECCu, 0x08936ED8u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o); *W(o + 0x3A0 + 24) = 0; *W(o + 0x3A0 + 4) = 0;
    gain3(c, o, K_LAST, b); move_moves233(c, o, 0x32, b[3]);
    leave_moves233(c, sv);
}

/* +7 on, 0x0887D144 last, +82 = 4 and move_moves233 2 x strength + 0x1B. */
SFA_FUNC(089111F0, start_82_2s_1b) {
    BACKS(0x08911210u, 0x08911218u, 0x08911220u, 0x08911240u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o);
    gain3(c, o, K_LAST, b);
    int32_t s = S8(o + 194);
    *H(o + 82) = 4;
    move_moves233(c, o, (uint32_t)((s << 1) + 0x1B) & 0xFFFF, b[3]);
    leave_moves233(c, sv);
}

/* +7 on, +83 = 0x32, 0x0887D144 first and move_moves233 0x1E. */
SFA_FUNC(0893EF48, start_83_1e) {
    BACKS(0x0893EF7Cu, 0x0893EF84u, 0x0893EF8Cu, 0x0893EF98u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o); *B(o + 0x52 + 1) = 0x32;
    gain3(c, o, K_FIRST, b); move_moves233(c, o, 0x1E, b[3]);
    leave_moves233(c, sv);
}

/* +7 on, a rise (y 4.0, fall -0.375, x still), 0x0887D144 last and move_moves233 0x1C. */
SFA_FUNC(088F0250, start_rise_1c) {
    BACKS(0x088F0288u, 0x088F0290u, 0x088F0298u, 0x088F02A4u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o); *W(o + 100) = 0x40000; *W(o + 108) = 0xFFFFA000u; *W(o + 96) = 0;
    gain3(c, o, K_LAST, b); move_moves233(c, o, 0x1C, b[3]);
    leave_moves233(c, sv);
}

/* +7 on, 0x0887D144 first, x 6.0 with brake -0.5 and move_moves233 strength + 0x1B. */
SFA_FUNC(088FE224, start_dash_1b) {
    BACKS(0x088FE244u, 0x088FE24Cu, 0x088FE254u, 0x088FE278u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o);
    gain3(c, o, K_FIRST, b);
    int32_t s = S8(o + 194);
    *W(o + 96) = 0x60000; *W(o + 104) = 0xFFFF8000u;
    move_moves233(c, o, (uint32_t)(s + 0x1B) & 0xFFFF, b[3]);
    leave_moves233(c, sv);
}

SFA_FUNC(0895E6A0, start_543_21) { BACKS(0x0895E6D0u, 0x0895E6D8u, 0x0895E6E0u, 0x0895E6F4u); start_696_543_21(c, b); }

SFA_FUNC(0898FC84, start_543_21b) { BACKS(0x0898FCB4u, 0x0898FCBCu, 0x0898FCC4u, 0x0898FCD8u); start_696_543_21(c, b); }

SFA_FUNC(089314D8, start_dash8_1e) { BACKS(0x08931510u, 0x08931518u, 0x08931520u, 0x08931534u); start_dash8(c, 0x1E, b); }

SFA_FUNC(08965410, start_dash8_34) { BACKS(0x08965448u, 0x08965450u, 0x08965458u, 0x0896546Cu); start_dash8(c, 0x34, b); }

/* +7 on, +696 = 1, +543 = 2, 0x0887D144 first and move_moves233 2 x strength + 0x36. */
SFA_FUNC(0895EC98, start_696_2s_36) {
    BACKS(0x0895ECCCu, 0x0895ECD4u, 0x0895ECDCu, 0x0895ECF4u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o); *B(o + 696) = 1; *B(o + 543) = 2;
    gain3(c, o, K_FIRST, b); move_moves233(c, o, s2(o, 0x36), b[3]);
    leave_moves233(c, sv);
}

/* +7 on, +543 = 2, 0x0887D144 first, +20 / +123 / +73 cleared and move_moves233 strength + 0x19. */
SFA_FUNC(0896816C, start_543_19) {
    BACKS(0x08968198u, 0x089681A0u, 0x089681A8u, 0x089681C8u);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o); *B(o + 543) = 2;
    gain3(c, o, K_FIRST, b);
    int32_t s = S8(o + 194);
    *H(o + 20) = 0; *B(o + 123) = 0; *B(o + 73) = 0;
    move_moves233(c, o, (uint32_t)(s + 0x19) & 0xFFFF, b[3]);
    leave_moves233(c, sv);
}

/* +7 on, +543 = 2, +696 / +123 cleared, 0x0887D144 first and move_moves233 2 x strength + 0x33. */
SFA_FUNC(0896D8D0, start_543_2s_33) {
    BACKS(0x0896D904u, 0x0896D90Cu, 0x0896D914u, 0x0896D92Cu);
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves233(c, o, sv);
    step_on_moves233(o); *B(o + 543) = 2; *B(o + 696) = 0; *B(o + 123) = 0;
    gain3(c, o, K_FIRST, b); move_moves233(c, o, s2(o, 0x33), b[3]);
    leave_moves233(c, sv);
}


void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887D144(Cpu *c);

static void call1_moves235(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_moves235(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves235(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void step_on_moves235(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

static void move_moves235(Cpu *c, gaddr o, uint32_t n, uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; f_088616EC(c);
}

/* (fighter): +7 on, +696 / +260 cleared, +543 = 2, +83 = 0xC, 0x0887D144, the gain, 0x088370D8, y's low
   half (strength + 1) x 256 and move_moves235 strength + 0x25. */
SFA_FUNC(089B1DE4, start_rise_25) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves235(c, o, sv);
    step_on_moves235(o); *B(o + 696) = 0; *B(o + 543) = 2; *B(o + 260) = 0; *B(o + 0x53) = 0xC;
    call1_moves235(c, o, f_0887D144, 0x089B1E28u);
    call1_moves235(c, o, f_0886D468, 0x089B1E30u);
    call1_moves235(c, o, f_088370D8, 0x089B1E38u);
    *H(o + 0x64) = (uint16_t)((S8(o + 194) + 1) << 8);
    move_moves235(c, o, (uint32_t)(S8(o + 194) + 0x25) & 0xFFFF, 0x089B1E60u);
    leave_moves235(c, sv);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0891F0C4(Cpu *c);

static void call1_moves239(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves239(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter_moves239(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves239(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): step 0: step 1, +262 = 1, +502 = 1 with +540 (else cleared and the meter by 4), 0x08837098
   and move strength + 0xD; step 1: on a frame flag step 2, +77 = 1, 0x0891F0C4, +824 cleared and +82 by
   strength from 0x08A64380, ticked; step 2: standing once ended, else +82 counts down (+262 cleared when
   it runs out) with 0x0886DB2C once out, ticked. */
SFA_FUNC(08919640, special_held_count) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves239(c, o, sv);
    uint32_t st = *B(o + 7);
    if (st == 0) {
        *B(o + 7) = 1; *B(o + 262) = 1;
        int32_t k = S8(o + 540);
        *B(o + 502) = 1;
        if (k == 0) { *B(o + 502) = 0; call2_moves239(c, o, 4, f_0886CA2C, 0x08919684u); }
        call1_moves239(c, o, f_08837098, 0x0891968Cu);
        call2_moves239(c, o, (uint32_t)(S8(o + 194) + 0xD) & 0xFFFF, f_088616EC, 0x089196A0u);
    } else if (st == 1) {
        if (S8(o + 77) != 0) {
            *B(o + 7) = 2; *B(o + 77) = 1;
            call1_moves239(c, o, f_0891F0C4, 0x089196CCu);
            *B(o + 0x334 + 4) = 0;
            *H(o + 82) = *B(0x08A64380u + (uint32_t)S8(o + 194));
        }
        call1_moves239(c, o, f_08861848, 0x089196F8u);
    } else if (st == 2) {
        if (S8(o + 75) < 0) call1_moves239(c, o, f_0886469C, 0x0891971Cu);
        else {
            int32_t t = S16(o + 82);
            if (t != 0) {
                *H(o + 82) = (uint16_t)(t - 1);
                if ((int16_t)(t - 1) != 0) { call1_moves239(c, o, f_08861848, 0x08919750u); leave_moves239(c, sv); return; }
                *B(o + 262) = 0;
            }
            call1_moves239(c, o, f_0886DB2C, 0x08919768u);
            call1_moves239(c, o, f_08861848, 0x08919770u);
        }
    }
    leave_moves239(c, sv);
}



void f_08861848(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D3558(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088F1DBC(Cpu *c);

/* the frame flag: +77 or +76, set (F_SET), below zero (F_NEG) or exactly 1 (F_ONE) */
enum { F_SET = 0, F_NEG = 0x100, F_ONE = 0x200 };

/* +237: -1, toward +81 (1 / -1) or toward +81 but 0 (0 / -1) */
enum { D_NEG, D_81, D_81_0 };

enum { T_AFTER, T_BEFORE };

/* the effect (0x0887FD2C or 0x088D3558) and the tick (0x08861848 or 0x088D3EC0) */
enum { X_FD2C = 0, X_3558 = 1 };

typedef struct {
    uint16_t flag; uint8_t dir, tick, kind, pre543; int16_t a, b; uint32_t bc, bt;
} CueStep;

static void call1_moves245(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void fx(Cpu *c, void (*fn)(Cpu *), gaddr o, int32_t a, int32_t b, uint32_t back) {
    ARG(0) = o; ARG(1) = (uint32_t)a; ARG(2) = (uint32_t)b; c->r[31] = back; fn(c);
}

static void enter_moves245(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves245(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int flag_on(gaddr o, uint16_t flag) {
    int32_t f = S8(o + (flag & 0xFF));
    if (flag & F_NEG) return f < 0;
    if (flag & F_ONE) return f == 1;
    return f != 0;
}

static uint8_t dir237(gaddr o, uint8_t dir) {
    if (dir == D_NEG) return 0xFF;
    if (S8(o + 81) == 0) return 0xFF;
    return dir == D_81 ? 1 : 0;
}

static void cue_step(Cpu *c, const CueStep *k) {
    gaddr o = ARG(0); uint32_t sv[2];
    void (*tick)(Cpu *) = k->kind == X_3558 ? f_088D3EC0 : f_08861848;
    if (k->pre543) *B(o + 543) = 2;
    enter_moves245(c, o, sv);
    if (k->tick == T_BEFORE) call1_moves245(c, o, tick, k->bt);
    if (flag_on(o, k->flag)) {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 237) = dir237(o, k->dir);
        fx(c, k->kind == X_3558 ? f_088D3558 : f_0887FD2C, o, k->a, k->b, k->bc);
    }
    if (k->tick == T_AFTER) call1_moves245(c, o, tick, k->bt);
    leave_moves245(c, sv);
}

SFA_FUNC(089BBAA0, fx3558_20) {
    static const CueStep k = { 77, D_NEG, T_AFTER, X_3558, 0, 0x20, 0x50, 0x089BBADCu, 0x089BBAE4u }; cue_step(c, &k);
}

SFA_FUNC(089C1F34, fx3558_m14) {
    static const CueStep k = { 77, D_NEG, T_AFTER, X_3558, 0, -0x14, 0x44, 0x089C1F70u, 0x089C1F78u }; cue_step(c, &k);
}

SFA_FUNC(089C21E0, fx3558_m10) {
    static const CueStep k = { 77, D_NEG, T_AFTER, X_3558, 0, -0x10, 0x48, 0x089C221Cu, 0x089C2224u }; cue_step(c, &k);
}

SFA_FUNC(089B68EC, fx3558_one_c) {
    static const CueStep k = { 76 | F_ONE, D_NEG, T_BEFORE, X_3558, 0, 0xC, 0x44, 0x089B6934u, 0x089B6900u };
    cue_step(c, &k);
}

SFA_FUNC(089B1E70, fx543_neg_m15) {
    static const CueStep k = { 77 | F_NEG, D_81_0, T_AFTER, X_FD2C, 1, -0x15, 0x58, 0x089B1EC4u, 0x089B1ECCu };
    cue_step(c, &k);
}

SFA_FUNC(0895E704, fx543_neg_m6) {
    static const CueStep k = { 77 | F_NEG, D_81, T_AFTER, X_FD2C, 1, -6, 0x16, 0x0895E75Cu, 0x0895E764u };
    cue_step(c, &k);
}

SFA_FUNC(0896D93C, fx543_neg_m2a) {
    static const CueStep k = { 77 | F_NEG, D_81, T_AFTER, X_FD2C, 1, -0x2A, 0x2B, 0x0896D994u, 0x0896D99Cu };
    cue_step(c, &k);
}

/* (fighter): on +77 +7 on, +237 toward +81, 0x088F1DBC and the effect at (0x28, 0x3C); ticked. */
SFA_FUNC(088F02B4, fx_1dbc_28) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves245(c, o, sv);
    if (S8(o + 77) != 0) {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 237) = S8(o + 81) != 0 ? 1 : 0xFF;
        call1_moves245(c, o, f_088F1DBC, 0x088F02FCu);
        fx(c, f_0887FD2C, o, 0x28, 0x3C, 0x088F030Cu);
    }
    call1_moves245(c, o, f_08861848, 0x088F0314u);
    leave_moves245(c, sv);
}

/* (fighter): +82 down; on +77 it clears, +7 on, +237 toward +81 and the effect at (0x11, 0x40); ticked. */
SFA_FUNC(089312B8, fx_count_11) {
    gaddr o = ARG(0); uint32_t sv[2];
    *H(o + 82) = (uint16_t)(S16(o + 82) - 1);
    int32_t f = S8(o + 77);
    enter_moves245(c, o, sv);
    if (f != 0) {
        *B(o + 77) = 0;
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 237) = S8(o + 81) != 0 ? 1 : 0xFF;
        fx(c, f_0887FD2C, o, 0x11, 0x40, 0x08931310u);
    }
    call1_moves245(c, o, f_08861848, 0x08931318u);
    leave_moves245(c, sv);
}

/* (fighter): ticked; on +77 first +7 on, +237 toward +81 and the effect at (-0x24, 0x3E). */
SFA_FUNC(089770CC, fx_m24_3e) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves245(c, o, sv);
    if (S8(o + 77) == 0) call1_moves245(c, o, f_08861848, 0x089770ECu);
    else {
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 237) = S8(o + 81) != 0 ? 1 : 0xFF;
        fx(c, f_0887FD2C, o, -0x24, 0x3E, 0x08977124u);
        call1_moves245(c, o, f_08861848, 0x0897712Cu);
    }
    leave_moves245(c, sv);
}



void f_08861848(Cpu *c);
void f_0887FC70(Cpu *c);
void f_0887FD2C(Cpu *c);

static void call1_moves246(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void fx_moves246(Cpu *c, void (*fn)(Cpu *), gaddr o, int32_t a, int32_t b, uint32_t back) {
    ARG(0) = o; ARG(1) = (uint32_t)a; ARG(2) = (uint32_t)b; c->r[31] = back; fn(c);
}

static void enter_moves246(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves246(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void step_on_moves246(gaddr o) { *B(o + 7) = (uint8_t)(*B(o + 7) + 1); }

static void face81(gaddr o) { *B(o + 237) = S8(o + 81) != 0 ? 1 : 0xFF; }

/* +7 on, +237 toward +81 and the effect at (a, b) */
static void go(Cpu *c, gaddr o, int32_t a, int32_t b, uint32_t back) {
    step_on_moves246(o); face81(o); fx_moves246(c, f_0887FD2C, o, a, b, back);
}

/* (fighter): on either frame flag (+76 / +77) the effect at (a, b); ticked. */
static void either_flag(Cpu *c, int32_t a, int32_t b, uint32_t bc, uint32_t bt) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves246(c, o, sv);
    if ((S8(o + 76) | S8(o + 77)) != 0) go(c, o, a, b, bc);
    call1_moves246(c, o, f_08861848, bt);
    leave_moves246(c, sv);
}

SFA_FUNC(088FE288, fx_either_m18) { either_flag(c, -0x18, 0x28, 0x088FE2E4u, 0x088FE2ECu); }

SFA_FUNC(0899BDF0, fx_either_ma) { either_flag(c, -0xA, 0x67, 0x0899BE4Cu, 0x0899BE54u); }

SFA_FUNC(0899C254, fx_either_30) { either_flag(c, 0x30, 0x3B, 0x0899C2B0u, 0x0899C2B8u); }

/* (fighter): +543 = 2; with +77 below zero the effect at (-6, 0x16); ticked. */
SFA_FUNC(0898FCE8, fx543_neg_m6b) {
    gaddr o = ARG(0); uint32_t sv[2];
    *B(o + 543) = 2;
    int32_t f = S8(o + 77);
    enter_moves246(c, o, sv);
    if (f & 0x80) go(c, o, -6, 0x16, 0x0898FD44u);
    call1_moves246(c, o, f_08861848, 0x0898FD4Cu);
    leave_moves246(c, sv);
}

/* (fighter): +82 down; on +77 step 2, +237 toward +81, the effect at (0x1E, 0x30) and 0x0887FC70 at
   (-0x2C, 0x30); ticked. */
SFA_FUNC(088F8EF0, fx_two_1e) {
    gaddr o = ARG(0); uint32_t sv[2];
    *H(o + 82) = (uint16_t)(S16(o + 82) - 1);
    int32_t f = S8(o + 77);
    enter_moves246(c, o, sv);
    if (f != 0) {
        *B(o + 7) = 2; face81(o);
        fx_moves246(c, f_0887FD2C, o, 0x1E, 0x30, 0x088F8F40u);
        fx_moves246(c, f_0887FC70, o, -0x2C, 0x30, 0x088F8F50u);
    }
    call1_moves246(c, o, f_08861848, 0x088F8F58u);
    leave_moves246(c, sv);
}

/* (fighter): ticked; on +77 first the effect at (0xF, 0x4E). */
SFA_FUNC(088FE018, fx_f_4e) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves246(c, o, sv);
    if (S8(o + 77) == 0) call1_moves246(c, o, f_08861848, 0x088FE038u);
    else { go(c, o, 0xF, 0x4E, 0x088FE078u); call1_moves246(c, o, f_08861848, 0x088FE080u); }
    leave_moves246(c, sv);
}

/* (fighter): +83 down; on +77 it clears and the effect at (0, 0x61); ticked. */
SFA_FUNC(0893EFA8, fx_83_0_61) {
    gaddr o = ARG(0); uint32_t sv[2];
    *B(o + 0x53) = (uint8_t)(S8(o + 0x53) - 1);
    int32_t f = S8(o + 77);
    enter_moves246(c, o, sv);
    if (f != 0) {
        step_on_moves246(o); *B(o + 77) = 0; face81(o);
        fx_moves246(c, f_0887FD2C, o, 0, 0x61, 0x0893F014u);
    }
    call1_moves246(c, o, f_08861848, 0x0893F01Cu);
    leave_moves246(c, sv);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887FD2C(Cpu *c);

static void call1_moves249(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void fx_moves249(Cpu *c, gaddr o, int32_t a, int32_t b, uint32_t back) {
    ARG(0) = o; ARG(1) = (uint32_t)a; ARG(2) = (uint32_t)b; c->r[31] = back; f_0887FD2C(c);
}

static void enter_moves249(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_moves249(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static void face81_moves249(gaddr o) { *B(o + 237) = S8(o + 81) != 0 ? 1 : 0xFF; }

/* (fighter): ticked; without a frame flag +7 on, +237 cleared, 0x0886E294, +573 from 0x08A708B0 by its
   result (by strength without +81), x by strength from 0x08A708A4 toward its facing and move strength +
   0x35; on a flag other than 2 it becomes 2, +237 toward +81 and the effect at (-0x1D, 5). */
SFA_FUNC(08936EE8, fx_or_dash_35) {
    gaddr o = ARG(0); uint32_t sv[2]; enter_moves249(c, o, sv);
    call1_moves249(c, o, f_08861848, 0x08936EFCu);
    int32_t k = S8(o + 77);
    if (k == 0) {
        *B(o + 77) = 0;
        *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
        *B(o + 237) = 0;
        call1_moves249(c, o, f_0886E294, 0x08936F24u);
        int32_t s = S8(o + 194);
        int32_t i = S8(o + 81) != 0 ? (int16_t)c->r[2] : s;
        *B(o + 573) = (uint8_t)*H(0x08A708B0u + (uint32_t)(i + i));
        uint32_t v = *W(0x08A708A4u + ((uint32_t)s << 2));
        *W(o + 96) = *B(o + 11) != 0 ? v : 0u - v;
        ARG(0) = o; ARG(1) = (uint32_t)(s + 0x35) & 0xFFFF; c->r[31] = 0x08936F94u; f_088616EC(c);
    } else if (k != 2) {
        *B(o + 77) = 2; face81_moves249(o);
        fx_moves249(c, o, -0x1D, 5, 0x08936FD8u);
    }
    leave_moves249(c, sv);
}


void f_0886163C(Cpu *c);
void f_088D2DDC(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D2E54(Cpu *c);
void f_088D3140(Cpu *c);
void f_088D3848(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088D4094(Cpu *c);
void f_089CB650(Cpu *c);

static void bump_parts150(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_parts150(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_parts150(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in_parts150(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_parts150(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

static void enter_parts150(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_parts150(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* The part animation ticked (s0 kept), then `post` looks at the character. */
static void ptick_then(Cpu *c, void (*post)(Cpu *, gaddr), uint32_t back) {
    gaddr o = ARG(0);
    uint32_t sv[2];
    enter_parts150(c, o, sv);
    call1_parts150(c, o, f_088D3EC0, back);
    post(c, o);
    leave_parts150(c, sv);
}

/* The voices of frame flags 2 - 4 (bank cues 9 / 0x13 / 0x15), flag 5 clearing +262; the flag taken. */
static void post_flag_voices(Cpu *c, gaddr o) {
    int32_t k = S8(o + 77);
    if (k == 2) { call2_parts150(c, o, 9, f_088D2E04, 0x089B5F70u); call2_parts150(c, o, 0x13, f_088D2E04, 0x089B5F7Cu); }
    else if (k == 3) call2_parts150(c, o, 0x13, f_088D2E04, 0x089B5F7Cu);
    else if (k == 4) { bump_parts150(o + 7); call2_parts150(c, o, 9, f_088D2E04, 0x089B5F9Cu); call2_parts150(c, o, 0x15, f_088D2E04, 0x089B5FA8u); }
    else if (k == 5) *B(o + 262) = 0;
    *B(o + 77) = 0;
}

static void post_3140_flag1(Cpu *c, gaddr o) {
    call1_parts150(c, o, f_088D3140, 0x089B5EDCu);
    if (S8(o + 77) == 1) bump_parts150(o + 7);
}

static void post_76_4094(Cpu *c, gaddr o) {
    if (S8(o + 76) == 0) { *B(o + 237) = 0; bump_parts150(o + 7); call1_parts150(c, o, f_088D4094, 0x089B697Cu); }
}

static void post_76_speed12(Cpu *c, gaddr o) {
    if (S8(o + 76) == 1) { *B(o + 76) = 0; bump_parts150(o + 7); *W(o + 96) = 0x120000; *W(o + 104) = 0; }
}

static void post_3140_76_stop(Cpu *c, gaddr o) {
    call1_parts150(c, o, f_088D3140, 0x089B6A7Cu);
    if (S8(o + 76) == 1) { *B(o + 76) = 0; bump_parts150(o + 7); *W(o + 96) = 0; *W(o + 104) = 0; }
}

static void post_77_4094_speed_a(Cpu *c, gaddr o) {
    if (S8(o + 77) == 0) {
        *B(o + 237) = 0; bump_parts150(o + 7);
        call1_parts150(c, o, f_088D4094, 0x089C1FC0u);
        *W(o + 96) = 0x140000; *W(o + 104) = 0;
    }
}

static void post_77_4094_speed_b(Cpu *c, gaddr o) {
    if (S8(o + 77) == 0) {
        *B(o + 237) = 0; bump_parts150(o + 7);
        call1_parts150(c, o, f_088D4094, 0x089C226Cu);
        *W(o + 96) = 0x140000; *W(o + 104) = 0;
    }
}

/* On a frame flag +7 steps on, +73 = 1, 0x088D2DDC and 0x088D3848. */
static void flag_2ddc(Cpu *c, gaddr o, uint32_t b1, uint32_t b2) {
    if (S8(o + 77) != 0) { bump_parts150(o + 7); *B(o + 73) = 1; call1_parts150(c, o, f_088D2DDC, b1); call1_parts150(c, o, f_088D3848, b2); }
}

static void post_2ddc_c(Cpu *c, gaddr o) { flag_2ddc(c, o, 0x089C9458u, 0x089C9460u); }

static void post_77_b650(Cpu *c, gaddr o) {
    if (S8(o + 77) != 0) {
        bump_parts150(o + 7);
        call2_parts150(c, o, 0, f_089CB650, 0x089C7A10u);
        *B(o + 536) = (uint8_t)(*B(o + 536) + 1);
        *H(o + 82) = 4;
    }
}

static void post_77_voices(Cpu *c, gaddr o) {
    if (S8(o + 77) == 0) {
        bump_parts150(o + 7);
        call2_parts150(c, o, 0x3E, f_088D2E54, 0x089B5E98u);
        call2_parts150(c, o, 0x1F, f_088D2E04, 0x089B5EA4u);
        call2_parts150(c, o, 0x13, f_088D2E04, 0x089B5EB0u);
    }
}

/* (character): when the animation ends back to standing (step 1 / 0 / 0 / 0, +372 cleared, move 0, and
   with `all` also +3 / +820 / +824 cleared); else the part ticked. */
static void end_or_ptick(Cpu *c, int all, uint32_t back_stand, uint32_t back_tick) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in_parts150(c, &ra);
    if (S8(o + 75) < 0) {
        *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0; *B(o + 372) = 0;
        if (all) { *B(o + 3) = 0; *W(o + 820) = 0; *W(o + 824) = 0; }
        call2_parts150(c, o, 0, f_0886163C, back_stand);
    } else call1_parts150(c, o, f_088D3EC0, back_tick);
    frame_out_parts150(c, ra);
}

SFA_FUNC(089B5F08, part_tick_flag_voices) { ptick_then(c, post_flag_voices, 0x089B5F1Cu); }

SFA_FUNC(089B5EC0, part_tick_3140_flag1) { ptick_then(c, post_3140_flag1, 0x089B5ED4u); }

SFA_FUNC(089B6944, part_tick_76_4094) { ptick_then(c, post_76_4094, 0x089B6958u); }

SFA_FUNC(089B6A10, part_tick_76_speed) { ptick_then(c, post_76_speed12, 0x089B6A24u); }

SFA_FUNC(089B6A60, part_tick_3140_76_stop) { ptick_then(c, post_3140_76_stop, 0x089B6A74u); }

SFA_FUNC(089C1F88, part_tick_77_4094) { ptick_then(c, post_77_4094_speed_a, 0x089C1F9Cu); }

SFA_FUNC(089C2234, part_tick_77_4094_b) { ptick_then(c, post_77_4094_speed_b, 0x089C2248u); }

SFA_FUNC(089C941C, part_tick_flag_2ddc_c) { ptick_then(c, post_2ddc_c, 0x089C9430u); }

SFA_FUNC(089C79D8, part_tick_77_b650) { ptick_then(c, post_77_b650, 0x089C79ECu); }

SFA_FUNC(089B5E60, part_tick_77_voices) { ptick_then(c, post_77_voices, 0x089B5E74u); }

SFA_FUNC(089BF140, part_end_or_tick_all) { end_or_ptick(c, 1, 0x089BF17Cu, 0x089BF190u); }



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_088D3EC0(Cpu *c);

static void call1_round157(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void enter_round157(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave_round157(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

static int ended(gaddr o) { return S8(o + 75) < 0; }

/* Ended: standing; else 0x0886DB2C and the part ticked. */
static void end_db2c_part(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (ended(o)) call1_round157(c, o, f_0886469C, b1);
    else { call1_round157(c, o, f_0886DB2C, b2); call1_round157(c, o, f_088D3EC0, b3); }
    leave_round157(c, sv);
}

/* Ended: standing; else 0x0886DB2C and ticked. */
static void end_db2c(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter_round157(c, o, sv);
    if (ended(o)) call1_round157(c, o, f_0886469C, b1);
    else { call1_round157(c, o, f_0886DB2C, b2); call1_round157(c, o, f_08861848, b3); }
    leave_round157(c, sv);
}

SFA_FUNC(089B5FC4, part_end_or_db2c_5fc4) { end_db2c_part(c, 0x089B5FE4u, 0x089B5FF4u, 0x089B5FFCu); }

SFA_FUNC(089B6124, part_end_or_db2c_6124) { end_db2c_part(c, 0x089B6144u, 0x089B6154u, 0x089B615Cu); }

SFA_FUNC(089C94FC, part_end_or_db2c_94fc) { end_db2c_part(c, 0x089C951Cu, 0x089C952Cu, 0x089C9534u); }

SFA_FUNC(0899BD20, move_end_or_db2c_bd20) { end_db2c(c, 0x0899BD40u, 0x0899BD50u, 0x0899BD58u); }



void f_0886DDCC(Cpu *c);

static void frame_s0_out_shapes442(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the routine for its step (+st) from one table, or another when its +o is k. Then g (obj). */
static void two_tables_then(Cpu *c, int o, int st, uint32_t k, uint32_t t1, uint32_t b1,
                            uint32_t t2, uint32_t b2, GuestFn g, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + o);
    ARG(0) = *B(c->r[16] + st);
    c->r[6] = k;
    *W(c->r[29] + 20) = c->r[31];
    int other = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    c->r[5] = other ? t2 : t1;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    c->r[31] = other ? b2 : b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16];
    c->r[31] = b3; g(c);
    frame_s0_out_shapes442(c);
}

SFA_FUNC(089C9B20, two_tables_089C9B20) { two_tables_then(c, 192, 7, 0x2u, 0x08AB5E78u, 0x089C9B5Cu, 0x08AB5E94u, 0x089C9B7Cu, f_0886DDCC, 0x089C9B84u); }


SFA_FUNC(088FDBF0, step_088FDBF0) { run_step(c, (uint32_t)S8(ARG(0) + 236), 0x08A4B9D4u, 5, 0x088FDC18u); }

SFA_FUNC(088FDF28, step_088FDF28) { run_step(c, *B(ARG(0) + 7), 0x08A4BA2Cu, 5, 0x088FDF50u); }

SFA_FUNC(088FDF5C, step_088FDF5C) { run_step(c, *B(ARG(0) + 7), 0x08A4BA48u, 5, 0x088FDF84u); }

SFA_FUNC(089071A0, step_089071A0) { run_step(c, *B(ARG(0) + 7), 0x08A539F4u, 5, 0x089071C8u); }

SFA_FUNC(089071D4, step_089071D4) { run_step(c, *B(ARG(0) + 7), 0x08A53A14u, 5, 0x089071FCu); }

SFA_FUNC(089074BC, step_089074BC) { run_step(c, *B(ARG(0) + 7), 0x08A53A6Cu, 5, 0x089074E4u); }

SFA_FUNC(089074F0, step_089074F0) { run_step(c, *B(ARG(0) + 7), 0x08A53A84u, 5, 0x08907518u); }

SFA_FUNC(0893BD2C, step_0893BD2C) { run_step(c, *B(ARG(0) + 7), 0x08A7435Cu, 5, 0x0893BD54u); }

SFA_FUNC(08943A80, step_08943A80) { run_step(c, *B(ARG(0) + 7), 0x08A764F4u, 5, 0x08943AA8u); }

SFA_FUNC(08967A24, step_08967A24) { run_step(c, *B(ARG(0) + 7), 0x08A8B7E8u, 5, 0x08967A4Cu); }

SFA_FUNC(08967BA8, step_08967BA8) { run_step(c, *B(ARG(0) + 7), 0x08A8B7F4u, 5, 0x08967BD0u); }

SFA_FUNC(0896CC20, step_0896CC20) { run_step(c, *B(ARG(0) + 7), 0x08A8DE10u, 5, 0x0896CC48u); }

SFA_FUNC(0896CE24, step_0896CE24) { run_step(c, *B(ARG(0) + 7), 0x08A8DE24u, 5, 0x0896CE4Cu); }

SFA_FUNC(0896D004, step_0896D004) { run_step(c, *B(ARG(0) + 7), 0x08A8DE38u, 5, 0x0896D02Cu); }

SFA_FUNC(089704BC, step_089704BC) { run_step(c, *B(ARG(0) + 4), 0x08A8E1B4u, 5, 0x089704E4u); }

SFA_FUNC(089705D0, step_089705D0) { run_step(c, *B(ARG(0) + 5), 0x08A8E1C4u, 5, 0x089705F8u); }

SFA_FUNC(089707D8, step_089707D8) { run_step(c, *B(ARG(0) + 4), 0x08A8E1D4u, 5, 0x08970800u); }

SFA_FUNC(089708E0, step_089708E0) { run_step(c, *B(ARG(0) + 4), 0x08A8E1E4u, 5, 0x08970908u); }

SFA_FUNC(089709EC, step_089709EC) { run_step(c, *B(ARG(0) + 4), 0x08A8E1F4u, 5, 0x08970A14u); }

SFA_FUNC(08973C0C, step_08973C0C) { run_step(c, *B(ARG(0) + 7), 0x08A9003Cu, 5, 0x08973C34u); }

SFA_FUNC(08977790, step_08977790) { run_step(c, *B(ARG(0) + 7), 0x08A9028Cu, 5, 0x089777B8u); }

SFA_FUNC(08977D34, step_08977D34) { run_step(c, (uint32_t)S8(ARG(0) + 192), 0x08A902D0u, 5, 0x08977D5Cu); }

SFA_FUNC(08977DA4, step_08977DA4) { run_step(c, *B(ARG(0) + 7), 0x08A902DCu, 5, 0x08977DCCu); }

SFA_FUNC(0897C640, step_0897C640) { run_step(c, *B(ARG(0) + 7), 0x08A9259Cu, 5, 0x0897C668u); }

SFA_FUNC(0897C6E0, step_0897C6E0) { run_step(c, *B(ARG(0) + 7), 0x08A925A4u, 5, 0x0897C708u); }

SFA_FUNC(0897C788, step_0897C788) { run_step(c, *B(ARG(0) + 7), 0x08A925ACu, 5, 0x0897C7B0u); }

SFA_FUNC(0897C850, step_0897C850) { run_step(c, *B(ARG(0) + 7), 0x08A925C4u, 5, 0x0897C878u); }

SFA_FUNC(0897C920, step_0897C920) { run_step(c, *B(ARG(0) + 7), 0x08A925DCu, 5, 0x0897C948u); }

SFA_FUNC(0898A9C8, step_0898A9C8) { run_step(c, *B(ARG(0) + 7), 0x08A956ACu, 5, 0x0898A9F0u); }

SFA_FUNC(0899B718, step_0899B718) { run_step(c, *B(ARG(0) + 7), 0x08A9ADE4u, 5, 0x0899B740u); }

SFA_FUNC(0899B9A0, step_0899B9A0) { run_step(c, *B(ARG(0) + 7), 0x08A9ADF0u, 5, 0x0899B9C8u); }

SFA_FUNC(089A64C0, step_089A64C0) { run_step(c, *B(ARG(0) + 7), 0x08A9E74Cu, 5, 0x089A64E8u); }

SFA_FUNC(089B2CD8, step_089B2CD8) { run_step(c, *B(ARG(0) + 4), 0x08AA3DA0u, 5, 0x089B2D00u); }

SFA_FUNC(089B2ED4, step_089B2ED4) { run_step(c, *B(ARG(0) + 4), 0x08AA3DB0u, 5, 0x089B2EFCu); }

SFA_FUNC(089B2FF4, step_089B2FF4) { run_step(c, *B(ARG(0) + 4), 0x08AA3DC0u, 5, 0x089B301Cu); }

SFA_FUNC(089B30F0, step_089B30F0) { run_step(c, *B(ARG(0) + 5), 0x08AA3DD0u, 5, 0x089B3118u); }

SFA_FUNC(089B322C, step_089B322C) { run_step(c, *B(ARG(0) + 4), 0x08AA3DDCu, 5, 0x089B3254u); }

SFA_FUNC(089B3328, step_089B3328) { run_step(c, *B(ARG(0) + 5), 0x08AA3DECu, 5, 0x089B3350u); }

SFA_FUNC(089C57AC, step_089C57AC) { run_step(c, *B(ARG(0) + 5), 0x08AB1880u, 5, 0x089C57D4u); }

SFA_FUNC(089C9544, step_089C9544) { run_step(c, *B(ARG(0) + 7), 0x08AB5E4Cu, 5, 0x089C956Cu); }

SFA_FUNC(089C96EC, step_089C96EC) { run_step(c, *B(ARG(0) + 7), 0x08AB5E58u, 5, 0x089C9714u); }

SFA_FUNC(089C988C, step_089C988C) { run_step(c, *B(ARG(0) + 7), 0x08AB5E68u, 5, 0x089C98B4u); }



/* ---------------------------------------------------------------- counters */
static void inc8(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

SFA_FUNC(08905224, step_on_4_d) { inc8(ARG(0) + 4); }

SFA_FUNC(08944E2C, set_7_1) { *B(ARG(0) + 7) = 1; }



#define BATTLE 0x092E1228u
#define WITH_S0(o) \
    uint32_t ra_ = c->r[31], s0_ = c->r[16]; \
    c->r[29] -= 0x20; *W(c->r[29] + 16) = s0_; *W(c->r[29] + 20) = ra_; c->r[16] = (o)
#define END_S0() do { c->r[16] = s0_; c->r[31] = ra_; c->r[29] += 0x20; } while (0)

void f_088D3B50(Cpu *c);

/* (object): +24 from its owner (+88); then, unless BATTLE +37 is set, its step by +4. */
static void step_with_owner_24(Cpu *c, gaddr table, uint32_t back1, uint32_t back2) {
    gaddr o = ARG(0); WITH_S0(o);
    uint16_t v = *H(*W(o + 88) + 24);
    *H(o + 24) = v;
    ARG(0) = v;
    c->r[31] = back1; f_088D3B50(c);
    if (c->r[2] == 0) {
        gaddr h = *W(table + (uint32_t)*B(o + 4) * 4);
        ARG(0) = o; ARG(1) = h;
        c->r[31] = back2;
        rt_call_indirect(c, h);
    }
    END_S0();
}

SFA_FUNC(089CC8A0, step_with_owner_24_a) { step_with_owner_24(c, 0x08AB6104u, 0x089CC8C0u, 0x089CC8E8u); }

SFA_FUNC(089CC8F8, step_with_owner_24_b) { step_with_owner_24(c, 0x08AB6114u, 0x089CC918u, 0x089CC940u); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_088219B0(Cpu *c);
void f_088764A8(Cpu *c);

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

SFA_FUNC(0893ACE0, animate_e) { WRAP20(0x0893ACF0u, f_088219B0); }

SFA_FUNC(08965D8C, call_088764A8_b) { WRAP20(0x08965D9Cu, f_088764A8); }



void f_0882196C(Cpu *c);
void f_088764A8(Cpu *c);

static uint8_t inc8_tiny3(gaddr a) { uint8_t v = (uint8_t)(*B(a) + 1); *B(a) = v; return v; }

/* (object): +4 on, then the animation at 0x08A737BC. */
SFA_FUNC(08941AE8, step_on_4_animation) {
    inc8_tiny3(ARG(0) + 4);
    ARG(2) = 0x08A70000u;
    ARG(1) = *W(0x08A737BCu);
    WRAP20(0x08941B08u, f_0882196C);
}

/* (object): its owner's (+88) +502 = 1, then 0x088764A8 (object, owner, 1). */
SFA_FUNC(08900A98, owner_502_then_088764A8) {
    gaddr w = *W(ARG(0) + 88);
    ARG(1) = w; ARG(2) = 1;
    *B(w + 502) = 1;
    WRAP20(0x08900AB0u, f_088764A8);
}

/* (object, from): step 1 (+4), +114 = -1, +9 = 2, +12 / +13 = from's. */
SFA_FUNC(089A8B48, start_from) {
    gaddr o = ARG(0), s = ARG(1);
    *B(o + 4) = 1;
    *H(o + 114) = 0xFFFF;
    *B(o + 9) = 2;
    *B(o + 13) = *B(s + 13);
    *B(o + 12) = (uint8_t)S8(s + 12);
}

/* (object): +5 on, speeds (0, 5.0) with changes (0, -0.28125), +0 = 2. */
SFA_FUNC(08970344, step_on_5_rise_5) {
    gaddr o = ARG(0);
    *W(o + 104) = 0;
    inc8_tiny3(o + 5);
    *W(o + 96) = 0;
    *W(o + 100) = 0x50000u; *W(o + 108) = 0xFFFFB800u;
    *B(o) = 2;
}



void f_0893B460(Cpu *c);

/* One call inside a 0x20 frame with the return address kept at +16, as the originals do. */
static void wrap_tiny4(Cpu *c, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += 0x20;
}

static uint8_t inc8_tiny4(gaddr a) { uint8_t v = (uint8_t)(*B(a) + 1); *B(a) = v; return v; }

/* (object): +5 on, then the animation by +78 (0x0893B460) with the new +5 in a1. */
SFA_FUNC(0893ACFC, step_on_5_animation) { ARG(1) = inc8_tiny4(ARG(0) + 5); wrap_tiny4(c, 0x0893AD14u, f_0893B460); }



/* (object, fighter): step 1 (+4), set up from the fighter (+24, +3 character, +12 - +14, +86, +164),
   +78 cleared. */
static void start_from_fighter(gaddr o, gaddr f) {
    *B(o + 4) = 1;
    *H(o + 24) = *H(f + 24);
    *B(o + 3) = (uint8_t)S8(f + 338);
    *B(o + 12) = (uint8_t)S8(f + 12);
    *B(o + 13) = *B(f + 13);
    uint8_t b14 = *B(f + 14);
    *B(o + 78) = 0;
    *B(o + 14) = b14;
    *H(o + 86) = *H(f + 86);
    *W(o + 164) = *W(f + 164);
}

SFA_FUNC(08917994, start_from_fighter_a) { start_from_fighter(ARG(0), ARG(1)); }

SFA_FUNC(08928A68, start_from_fighter_b) { start_from_fighter(ARG(0), ARG(1)); }

