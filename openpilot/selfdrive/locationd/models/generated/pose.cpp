#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_4765281528706917766) {
   out_4765281528706917766[0] = delta_x[0] + nom_x[0];
   out_4765281528706917766[1] = delta_x[1] + nom_x[1];
   out_4765281528706917766[2] = delta_x[2] + nom_x[2];
   out_4765281528706917766[3] = delta_x[3] + nom_x[3];
   out_4765281528706917766[4] = delta_x[4] + nom_x[4];
   out_4765281528706917766[5] = delta_x[5] + nom_x[5];
   out_4765281528706917766[6] = delta_x[6] + nom_x[6];
   out_4765281528706917766[7] = delta_x[7] + nom_x[7];
   out_4765281528706917766[8] = delta_x[8] + nom_x[8];
   out_4765281528706917766[9] = delta_x[9] + nom_x[9];
   out_4765281528706917766[10] = delta_x[10] + nom_x[10];
   out_4765281528706917766[11] = delta_x[11] + nom_x[11];
   out_4765281528706917766[12] = delta_x[12] + nom_x[12];
   out_4765281528706917766[13] = delta_x[13] + nom_x[13];
   out_4765281528706917766[14] = delta_x[14] + nom_x[14];
   out_4765281528706917766[15] = delta_x[15] + nom_x[15];
   out_4765281528706917766[16] = delta_x[16] + nom_x[16];
   out_4765281528706917766[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4205603010112746157) {
   out_4205603010112746157[0] = -nom_x[0] + true_x[0];
   out_4205603010112746157[1] = -nom_x[1] + true_x[1];
   out_4205603010112746157[2] = -nom_x[2] + true_x[2];
   out_4205603010112746157[3] = -nom_x[3] + true_x[3];
   out_4205603010112746157[4] = -nom_x[4] + true_x[4];
   out_4205603010112746157[5] = -nom_x[5] + true_x[5];
   out_4205603010112746157[6] = -nom_x[6] + true_x[6];
   out_4205603010112746157[7] = -nom_x[7] + true_x[7];
   out_4205603010112746157[8] = -nom_x[8] + true_x[8];
   out_4205603010112746157[9] = -nom_x[9] + true_x[9];
   out_4205603010112746157[10] = -nom_x[10] + true_x[10];
   out_4205603010112746157[11] = -nom_x[11] + true_x[11];
   out_4205603010112746157[12] = -nom_x[12] + true_x[12];
   out_4205603010112746157[13] = -nom_x[13] + true_x[13];
   out_4205603010112746157[14] = -nom_x[14] + true_x[14];
   out_4205603010112746157[15] = -nom_x[15] + true_x[15];
   out_4205603010112746157[16] = -nom_x[16] + true_x[16];
   out_4205603010112746157[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6862833981966583192) {
   out_6862833981966583192[0] = 1.0;
   out_6862833981966583192[1] = 0.0;
   out_6862833981966583192[2] = 0.0;
   out_6862833981966583192[3] = 0.0;
   out_6862833981966583192[4] = 0.0;
   out_6862833981966583192[5] = 0.0;
   out_6862833981966583192[6] = 0.0;
   out_6862833981966583192[7] = 0.0;
   out_6862833981966583192[8] = 0.0;
   out_6862833981966583192[9] = 0.0;
   out_6862833981966583192[10] = 0.0;
   out_6862833981966583192[11] = 0.0;
   out_6862833981966583192[12] = 0.0;
   out_6862833981966583192[13] = 0.0;
   out_6862833981966583192[14] = 0.0;
   out_6862833981966583192[15] = 0.0;
   out_6862833981966583192[16] = 0.0;
   out_6862833981966583192[17] = 0.0;
   out_6862833981966583192[18] = 0.0;
   out_6862833981966583192[19] = 1.0;
   out_6862833981966583192[20] = 0.0;
   out_6862833981966583192[21] = 0.0;
   out_6862833981966583192[22] = 0.0;
   out_6862833981966583192[23] = 0.0;
   out_6862833981966583192[24] = 0.0;
   out_6862833981966583192[25] = 0.0;
   out_6862833981966583192[26] = 0.0;
   out_6862833981966583192[27] = 0.0;
   out_6862833981966583192[28] = 0.0;
   out_6862833981966583192[29] = 0.0;
   out_6862833981966583192[30] = 0.0;
   out_6862833981966583192[31] = 0.0;
   out_6862833981966583192[32] = 0.0;
   out_6862833981966583192[33] = 0.0;
   out_6862833981966583192[34] = 0.0;
   out_6862833981966583192[35] = 0.0;
   out_6862833981966583192[36] = 0.0;
   out_6862833981966583192[37] = 0.0;
   out_6862833981966583192[38] = 1.0;
   out_6862833981966583192[39] = 0.0;
   out_6862833981966583192[40] = 0.0;
   out_6862833981966583192[41] = 0.0;
   out_6862833981966583192[42] = 0.0;
   out_6862833981966583192[43] = 0.0;
   out_6862833981966583192[44] = 0.0;
   out_6862833981966583192[45] = 0.0;
   out_6862833981966583192[46] = 0.0;
   out_6862833981966583192[47] = 0.0;
   out_6862833981966583192[48] = 0.0;
   out_6862833981966583192[49] = 0.0;
   out_6862833981966583192[50] = 0.0;
   out_6862833981966583192[51] = 0.0;
   out_6862833981966583192[52] = 0.0;
   out_6862833981966583192[53] = 0.0;
   out_6862833981966583192[54] = 0.0;
   out_6862833981966583192[55] = 0.0;
   out_6862833981966583192[56] = 0.0;
   out_6862833981966583192[57] = 1.0;
   out_6862833981966583192[58] = 0.0;
   out_6862833981966583192[59] = 0.0;
   out_6862833981966583192[60] = 0.0;
   out_6862833981966583192[61] = 0.0;
   out_6862833981966583192[62] = 0.0;
   out_6862833981966583192[63] = 0.0;
   out_6862833981966583192[64] = 0.0;
   out_6862833981966583192[65] = 0.0;
   out_6862833981966583192[66] = 0.0;
   out_6862833981966583192[67] = 0.0;
   out_6862833981966583192[68] = 0.0;
   out_6862833981966583192[69] = 0.0;
   out_6862833981966583192[70] = 0.0;
   out_6862833981966583192[71] = 0.0;
   out_6862833981966583192[72] = 0.0;
   out_6862833981966583192[73] = 0.0;
   out_6862833981966583192[74] = 0.0;
   out_6862833981966583192[75] = 0.0;
   out_6862833981966583192[76] = 1.0;
   out_6862833981966583192[77] = 0.0;
   out_6862833981966583192[78] = 0.0;
   out_6862833981966583192[79] = 0.0;
   out_6862833981966583192[80] = 0.0;
   out_6862833981966583192[81] = 0.0;
   out_6862833981966583192[82] = 0.0;
   out_6862833981966583192[83] = 0.0;
   out_6862833981966583192[84] = 0.0;
   out_6862833981966583192[85] = 0.0;
   out_6862833981966583192[86] = 0.0;
   out_6862833981966583192[87] = 0.0;
   out_6862833981966583192[88] = 0.0;
   out_6862833981966583192[89] = 0.0;
   out_6862833981966583192[90] = 0.0;
   out_6862833981966583192[91] = 0.0;
   out_6862833981966583192[92] = 0.0;
   out_6862833981966583192[93] = 0.0;
   out_6862833981966583192[94] = 0.0;
   out_6862833981966583192[95] = 1.0;
   out_6862833981966583192[96] = 0.0;
   out_6862833981966583192[97] = 0.0;
   out_6862833981966583192[98] = 0.0;
   out_6862833981966583192[99] = 0.0;
   out_6862833981966583192[100] = 0.0;
   out_6862833981966583192[101] = 0.0;
   out_6862833981966583192[102] = 0.0;
   out_6862833981966583192[103] = 0.0;
   out_6862833981966583192[104] = 0.0;
   out_6862833981966583192[105] = 0.0;
   out_6862833981966583192[106] = 0.0;
   out_6862833981966583192[107] = 0.0;
   out_6862833981966583192[108] = 0.0;
   out_6862833981966583192[109] = 0.0;
   out_6862833981966583192[110] = 0.0;
   out_6862833981966583192[111] = 0.0;
   out_6862833981966583192[112] = 0.0;
   out_6862833981966583192[113] = 0.0;
   out_6862833981966583192[114] = 1.0;
   out_6862833981966583192[115] = 0.0;
   out_6862833981966583192[116] = 0.0;
   out_6862833981966583192[117] = 0.0;
   out_6862833981966583192[118] = 0.0;
   out_6862833981966583192[119] = 0.0;
   out_6862833981966583192[120] = 0.0;
   out_6862833981966583192[121] = 0.0;
   out_6862833981966583192[122] = 0.0;
   out_6862833981966583192[123] = 0.0;
   out_6862833981966583192[124] = 0.0;
   out_6862833981966583192[125] = 0.0;
   out_6862833981966583192[126] = 0.0;
   out_6862833981966583192[127] = 0.0;
   out_6862833981966583192[128] = 0.0;
   out_6862833981966583192[129] = 0.0;
   out_6862833981966583192[130] = 0.0;
   out_6862833981966583192[131] = 0.0;
   out_6862833981966583192[132] = 0.0;
   out_6862833981966583192[133] = 1.0;
   out_6862833981966583192[134] = 0.0;
   out_6862833981966583192[135] = 0.0;
   out_6862833981966583192[136] = 0.0;
   out_6862833981966583192[137] = 0.0;
   out_6862833981966583192[138] = 0.0;
   out_6862833981966583192[139] = 0.0;
   out_6862833981966583192[140] = 0.0;
   out_6862833981966583192[141] = 0.0;
   out_6862833981966583192[142] = 0.0;
   out_6862833981966583192[143] = 0.0;
   out_6862833981966583192[144] = 0.0;
   out_6862833981966583192[145] = 0.0;
   out_6862833981966583192[146] = 0.0;
   out_6862833981966583192[147] = 0.0;
   out_6862833981966583192[148] = 0.0;
   out_6862833981966583192[149] = 0.0;
   out_6862833981966583192[150] = 0.0;
   out_6862833981966583192[151] = 0.0;
   out_6862833981966583192[152] = 1.0;
   out_6862833981966583192[153] = 0.0;
   out_6862833981966583192[154] = 0.0;
   out_6862833981966583192[155] = 0.0;
   out_6862833981966583192[156] = 0.0;
   out_6862833981966583192[157] = 0.0;
   out_6862833981966583192[158] = 0.0;
   out_6862833981966583192[159] = 0.0;
   out_6862833981966583192[160] = 0.0;
   out_6862833981966583192[161] = 0.0;
   out_6862833981966583192[162] = 0.0;
   out_6862833981966583192[163] = 0.0;
   out_6862833981966583192[164] = 0.0;
   out_6862833981966583192[165] = 0.0;
   out_6862833981966583192[166] = 0.0;
   out_6862833981966583192[167] = 0.0;
   out_6862833981966583192[168] = 0.0;
   out_6862833981966583192[169] = 0.0;
   out_6862833981966583192[170] = 0.0;
   out_6862833981966583192[171] = 1.0;
   out_6862833981966583192[172] = 0.0;
   out_6862833981966583192[173] = 0.0;
   out_6862833981966583192[174] = 0.0;
   out_6862833981966583192[175] = 0.0;
   out_6862833981966583192[176] = 0.0;
   out_6862833981966583192[177] = 0.0;
   out_6862833981966583192[178] = 0.0;
   out_6862833981966583192[179] = 0.0;
   out_6862833981966583192[180] = 0.0;
   out_6862833981966583192[181] = 0.0;
   out_6862833981966583192[182] = 0.0;
   out_6862833981966583192[183] = 0.0;
   out_6862833981966583192[184] = 0.0;
   out_6862833981966583192[185] = 0.0;
   out_6862833981966583192[186] = 0.0;
   out_6862833981966583192[187] = 0.0;
   out_6862833981966583192[188] = 0.0;
   out_6862833981966583192[189] = 0.0;
   out_6862833981966583192[190] = 1.0;
   out_6862833981966583192[191] = 0.0;
   out_6862833981966583192[192] = 0.0;
   out_6862833981966583192[193] = 0.0;
   out_6862833981966583192[194] = 0.0;
   out_6862833981966583192[195] = 0.0;
   out_6862833981966583192[196] = 0.0;
   out_6862833981966583192[197] = 0.0;
   out_6862833981966583192[198] = 0.0;
   out_6862833981966583192[199] = 0.0;
   out_6862833981966583192[200] = 0.0;
   out_6862833981966583192[201] = 0.0;
   out_6862833981966583192[202] = 0.0;
   out_6862833981966583192[203] = 0.0;
   out_6862833981966583192[204] = 0.0;
   out_6862833981966583192[205] = 0.0;
   out_6862833981966583192[206] = 0.0;
   out_6862833981966583192[207] = 0.0;
   out_6862833981966583192[208] = 0.0;
   out_6862833981966583192[209] = 1.0;
   out_6862833981966583192[210] = 0.0;
   out_6862833981966583192[211] = 0.0;
   out_6862833981966583192[212] = 0.0;
   out_6862833981966583192[213] = 0.0;
   out_6862833981966583192[214] = 0.0;
   out_6862833981966583192[215] = 0.0;
   out_6862833981966583192[216] = 0.0;
   out_6862833981966583192[217] = 0.0;
   out_6862833981966583192[218] = 0.0;
   out_6862833981966583192[219] = 0.0;
   out_6862833981966583192[220] = 0.0;
   out_6862833981966583192[221] = 0.0;
   out_6862833981966583192[222] = 0.0;
   out_6862833981966583192[223] = 0.0;
   out_6862833981966583192[224] = 0.0;
   out_6862833981966583192[225] = 0.0;
   out_6862833981966583192[226] = 0.0;
   out_6862833981966583192[227] = 0.0;
   out_6862833981966583192[228] = 1.0;
   out_6862833981966583192[229] = 0.0;
   out_6862833981966583192[230] = 0.0;
   out_6862833981966583192[231] = 0.0;
   out_6862833981966583192[232] = 0.0;
   out_6862833981966583192[233] = 0.0;
   out_6862833981966583192[234] = 0.0;
   out_6862833981966583192[235] = 0.0;
   out_6862833981966583192[236] = 0.0;
   out_6862833981966583192[237] = 0.0;
   out_6862833981966583192[238] = 0.0;
   out_6862833981966583192[239] = 0.0;
   out_6862833981966583192[240] = 0.0;
   out_6862833981966583192[241] = 0.0;
   out_6862833981966583192[242] = 0.0;
   out_6862833981966583192[243] = 0.0;
   out_6862833981966583192[244] = 0.0;
   out_6862833981966583192[245] = 0.0;
   out_6862833981966583192[246] = 0.0;
   out_6862833981966583192[247] = 1.0;
   out_6862833981966583192[248] = 0.0;
   out_6862833981966583192[249] = 0.0;
   out_6862833981966583192[250] = 0.0;
   out_6862833981966583192[251] = 0.0;
   out_6862833981966583192[252] = 0.0;
   out_6862833981966583192[253] = 0.0;
   out_6862833981966583192[254] = 0.0;
   out_6862833981966583192[255] = 0.0;
   out_6862833981966583192[256] = 0.0;
   out_6862833981966583192[257] = 0.0;
   out_6862833981966583192[258] = 0.0;
   out_6862833981966583192[259] = 0.0;
   out_6862833981966583192[260] = 0.0;
   out_6862833981966583192[261] = 0.0;
   out_6862833981966583192[262] = 0.0;
   out_6862833981966583192[263] = 0.0;
   out_6862833981966583192[264] = 0.0;
   out_6862833981966583192[265] = 0.0;
   out_6862833981966583192[266] = 1.0;
   out_6862833981966583192[267] = 0.0;
   out_6862833981966583192[268] = 0.0;
   out_6862833981966583192[269] = 0.0;
   out_6862833981966583192[270] = 0.0;
   out_6862833981966583192[271] = 0.0;
   out_6862833981966583192[272] = 0.0;
   out_6862833981966583192[273] = 0.0;
   out_6862833981966583192[274] = 0.0;
   out_6862833981966583192[275] = 0.0;
   out_6862833981966583192[276] = 0.0;
   out_6862833981966583192[277] = 0.0;
   out_6862833981966583192[278] = 0.0;
   out_6862833981966583192[279] = 0.0;
   out_6862833981966583192[280] = 0.0;
   out_6862833981966583192[281] = 0.0;
   out_6862833981966583192[282] = 0.0;
   out_6862833981966583192[283] = 0.0;
   out_6862833981966583192[284] = 0.0;
   out_6862833981966583192[285] = 1.0;
   out_6862833981966583192[286] = 0.0;
   out_6862833981966583192[287] = 0.0;
   out_6862833981966583192[288] = 0.0;
   out_6862833981966583192[289] = 0.0;
   out_6862833981966583192[290] = 0.0;
   out_6862833981966583192[291] = 0.0;
   out_6862833981966583192[292] = 0.0;
   out_6862833981966583192[293] = 0.0;
   out_6862833981966583192[294] = 0.0;
   out_6862833981966583192[295] = 0.0;
   out_6862833981966583192[296] = 0.0;
   out_6862833981966583192[297] = 0.0;
   out_6862833981966583192[298] = 0.0;
   out_6862833981966583192[299] = 0.0;
   out_6862833981966583192[300] = 0.0;
   out_6862833981966583192[301] = 0.0;
   out_6862833981966583192[302] = 0.0;
   out_6862833981966583192[303] = 0.0;
   out_6862833981966583192[304] = 1.0;
   out_6862833981966583192[305] = 0.0;
   out_6862833981966583192[306] = 0.0;
   out_6862833981966583192[307] = 0.0;
   out_6862833981966583192[308] = 0.0;
   out_6862833981966583192[309] = 0.0;
   out_6862833981966583192[310] = 0.0;
   out_6862833981966583192[311] = 0.0;
   out_6862833981966583192[312] = 0.0;
   out_6862833981966583192[313] = 0.0;
   out_6862833981966583192[314] = 0.0;
   out_6862833981966583192[315] = 0.0;
   out_6862833981966583192[316] = 0.0;
   out_6862833981966583192[317] = 0.0;
   out_6862833981966583192[318] = 0.0;
   out_6862833981966583192[319] = 0.0;
   out_6862833981966583192[320] = 0.0;
   out_6862833981966583192[321] = 0.0;
   out_6862833981966583192[322] = 0.0;
   out_6862833981966583192[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4045355497214314262) {
   out_4045355497214314262[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4045355497214314262[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4045355497214314262[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4045355497214314262[3] = dt*state[12] + state[3];
   out_4045355497214314262[4] = dt*state[13] + state[4];
   out_4045355497214314262[5] = dt*state[14] + state[5];
   out_4045355497214314262[6] = state[6];
   out_4045355497214314262[7] = state[7];
   out_4045355497214314262[8] = state[8];
   out_4045355497214314262[9] = state[9];
   out_4045355497214314262[10] = state[10];
   out_4045355497214314262[11] = state[11];
   out_4045355497214314262[12] = state[12];
   out_4045355497214314262[13] = state[13];
   out_4045355497214314262[14] = state[14];
   out_4045355497214314262[15] = state[15];
   out_4045355497214314262[16] = state[16];
   out_4045355497214314262[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1544235331201729400) {
   out_1544235331201729400[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1544235331201729400[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1544235331201729400[2] = 0;
   out_1544235331201729400[3] = 0;
   out_1544235331201729400[4] = 0;
   out_1544235331201729400[5] = 0;
   out_1544235331201729400[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1544235331201729400[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1544235331201729400[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1544235331201729400[9] = 0;
   out_1544235331201729400[10] = 0;
   out_1544235331201729400[11] = 0;
   out_1544235331201729400[12] = 0;
   out_1544235331201729400[13] = 0;
   out_1544235331201729400[14] = 0;
   out_1544235331201729400[15] = 0;
   out_1544235331201729400[16] = 0;
   out_1544235331201729400[17] = 0;
   out_1544235331201729400[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1544235331201729400[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1544235331201729400[20] = 0;
   out_1544235331201729400[21] = 0;
   out_1544235331201729400[22] = 0;
   out_1544235331201729400[23] = 0;
   out_1544235331201729400[24] = 0;
   out_1544235331201729400[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1544235331201729400[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1544235331201729400[27] = 0;
   out_1544235331201729400[28] = 0;
   out_1544235331201729400[29] = 0;
   out_1544235331201729400[30] = 0;
   out_1544235331201729400[31] = 0;
   out_1544235331201729400[32] = 0;
   out_1544235331201729400[33] = 0;
   out_1544235331201729400[34] = 0;
   out_1544235331201729400[35] = 0;
   out_1544235331201729400[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1544235331201729400[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1544235331201729400[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1544235331201729400[39] = 0;
   out_1544235331201729400[40] = 0;
   out_1544235331201729400[41] = 0;
   out_1544235331201729400[42] = 0;
   out_1544235331201729400[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1544235331201729400[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1544235331201729400[45] = 0;
   out_1544235331201729400[46] = 0;
   out_1544235331201729400[47] = 0;
   out_1544235331201729400[48] = 0;
   out_1544235331201729400[49] = 0;
   out_1544235331201729400[50] = 0;
   out_1544235331201729400[51] = 0;
   out_1544235331201729400[52] = 0;
   out_1544235331201729400[53] = 0;
   out_1544235331201729400[54] = 0;
   out_1544235331201729400[55] = 0;
   out_1544235331201729400[56] = 0;
   out_1544235331201729400[57] = 1;
   out_1544235331201729400[58] = 0;
   out_1544235331201729400[59] = 0;
   out_1544235331201729400[60] = 0;
   out_1544235331201729400[61] = 0;
   out_1544235331201729400[62] = 0;
   out_1544235331201729400[63] = 0;
   out_1544235331201729400[64] = 0;
   out_1544235331201729400[65] = 0;
   out_1544235331201729400[66] = dt;
   out_1544235331201729400[67] = 0;
   out_1544235331201729400[68] = 0;
   out_1544235331201729400[69] = 0;
   out_1544235331201729400[70] = 0;
   out_1544235331201729400[71] = 0;
   out_1544235331201729400[72] = 0;
   out_1544235331201729400[73] = 0;
   out_1544235331201729400[74] = 0;
   out_1544235331201729400[75] = 0;
   out_1544235331201729400[76] = 1;
   out_1544235331201729400[77] = 0;
   out_1544235331201729400[78] = 0;
   out_1544235331201729400[79] = 0;
   out_1544235331201729400[80] = 0;
   out_1544235331201729400[81] = 0;
   out_1544235331201729400[82] = 0;
   out_1544235331201729400[83] = 0;
   out_1544235331201729400[84] = 0;
   out_1544235331201729400[85] = dt;
   out_1544235331201729400[86] = 0;
   out_1544235331201729400[87] = 0;
   out_1544235331201729400[88] = 0;
   out_1544235331201729400[89] = 0;
   out_1544235331201729400[90] = 0;
   out_1544235331201729400[91] = 0;
   out_1544235331201729400[92] = 0;
   out_1544235331201729400[93] = 0;
   out_1544235331201729400[94] = 0;
   out_1544235331201729400[95] = 1;
   out_1544235331201729400[96] = 0;
   out_1544235331201729400[97] = 0;
   out_1544235331201729400[98] = 0;
   out_1544235331201729400[99] = 0;
   out_1544235331201729400[100] = 0;
   out_1544235331201729400[101] = 0;
   out_1544235331201729400[102] = 0;
   out_1544235331201729400[103] = 0;
   out_1544235331201729400[104] = dt;
   out_1544235331201729400[105] = 0;
   out_1544235331201729400[106] = 0;
   out_1544235331201729400[107] = 0;
   out_1544235331201729400[108] = 0;
   out_1544235331201729400[109] = 0;
   out_1544235331201729400[110] = 0;
   out_1544235331201729400[111] = 0;
   out_1544235331201729400[112] = 0;
   out_1544235331201729400[113] = 0;
   out_1544235331201729400[114] = 1;
   out_1544235331201729400[115] = 0;
   out_1544235331201729400[116] = 0;
   out_1544235331201729400[117] = 0;
   out_1544235331201729400[118] = 0;
   out_1544235331201729400[119] = 0;
   out_1544235331201729400[120] = 0;
   out_1544235331201729400[121] = 0;
   out_1544235331201729400[122] = 0;
   out_1544235331201729400[123] = 0;
   out_1544235331201729400[124] = 0;
   out_1544235331201729400[125] = 0;
   out_1544235331201729400[126] = 0;
   out_1544235331201729400[127] = 0;
   out_1544235331201729400[128] = 0;
   out_1544235331201729400[129] = 0;
   out_1544235331201729400[130] = 0;
   out_1544235331201729400[131] = 0;
   out_1544235331201729400[132] = 0;
   out_1544235331201729400[133] = 1;
   out_1544235331201729400[134] = 0;
   out_1544235331201729400[135] = 0;
   out_1544235331201729400[136] = 0;
   out_1544235331201729400[137] = 0;
   out_1544235331201729400[138] = 0;
   out_1544235331201729400[139] = 0;
   out_1544235331201729400[140] = 0;
   out_1544235331201729400[141] = 0;
   out_1544235331201729400[142] = 0;
   out_1544235331201729400[143] = 0;
   out_1544235331201729400[144] = 0;
   out_1544235331201729400[145] = 0;
   out_1544235331201729400[146] = 0;
   out_1544235331201729400[147] = 0;
   out_1544235331201729400[148] = 0;
   out_1544235331201729400[149] = 0;
   out_1544235331201729400[150] = 0;
   out_1544235331201729400[151] = 0;
   out_1544235331201729400[152] = 1;
   out_1544235331201729400[153] = 0;
   out_1544235331201729400[154] = 0;
   out_1544235331201729400[155] = 0;
   out_1544235331201729400[156] = 0;
   out_1544235331201729400[157] = 0;
   out_1544235331201729400[158] = 0;
   out_1544235331201729400[159] = 0;
   out_1544235331201729400[160] = 0;
   out_1544235331201729400[161] = 0;
   out_1544235331201729400[162] = 0;
   out_1544235331201729400[163] = 0;
   out_1544235331201729400[164] = 0;
   out_1544235331201729400[165] = 0;
   out_1544235331201729400[166] = 0;
   out_1544235331201729400[167] = 0;
   out_1544235331201729400[168] = 0;
   out_1544235331201729400[169] = 0;
   out_1544235331201729400[170] = 0;
   out_1544235331201729400[171] = 1;
   out_1544235331201729400[172] = 0;
   out_1544235331201729400[173] = 0;
   out_1544235331201729400[174] = 0;
   out_1544235331201729400[175] = 0;
   out_1544235331201729400[176] = 0;
   out_1544235331201729400[177] = 0;
   out_1544235331201729400[178] = 0;
   out_1544235331201729400[179] = 0;
   out_1544235331201729400[180] = 0;
   out_1544235331201729400[181] = 0;
   out_1544235331201729400[182] = 0;
   out_1544235331201729400[183] = 0;
   out_1544235331201729400[184] = 0;
   out_1544235331201729400[185] = 0;
   out_1544235331201729400[186] = 0;
   out_1544235331201729400[187] = 0;
   out_1544235331201729400[188] = 0;
   out_1544235331201729400[189] = 0;
   out_1544235331201729400[190] = 1;
   out_1544235331201729400[191] = 0;
   out_1544235331201729400[192] = 0;
   out_1544235331201729400[193] = 0;
   out_1544235331201729400[194] = 0;
   out_1544235331201729400[195] = 0;
   out_1544235331201729400[196] = 0;
   out_1544235331201729400[197] = 0;
   out_1544235331201729400[198] = 0;
   out_1544235331201729400[199] = 0;
   out_1544235331201729400[200] = 0;
   out_1544235331201729400[201] = 0;
   out_1544235331201729400[202] = 0;
   out_1544235331201729400[203] = 0;
   out_1544235331201729400[204] = 0;
   out_1544235331201729400[205] = 0;
   out_1544235331201729400[206] = 0;
   out_1544235331201729400[207] = 0;
   out_1544235331201729400[208] = 0;
   out_1544235331201729400[209] = 1;
   out_1544235331201729400[210] = 0;
   out_1544235331201729400[211] = 0;
   out_1544235331201729400[212] = 0;
   out_1544235331201729400[213] = 0;
   out_1544235331201729400[214] = 0;
   out_1544235331201729400[215] = 0;
   out_1544235331201729400[216] = 0;
   out_1544235331201729400[217] = 0;
   out_1544235331201729400[218] = 0;
   out_1544235331201729400[219] = 0;
   out_1544235331201729400[220] = 0;
   out_1544235331201729400[221] = 0;
   out_1544235331201729400[222] = 0;
   out_1544235331201729400[223] = 0;
   out_1544235331201729400[224] = 0;
   out_1544235331201729400[225] = 0;
   out_1544235331201729400[226] = 0;
   out_1544235331201729400[227] = 0;
   out_1544235331201729400[228] = 1;
   out_1544235331201729400[229] = 0;
   out_1544235331201729400[230] = 0;
   out_1544235331201729400[231] = 0;
   out_1544235331201729400[232] = 0;
   out_1544235331201729400[233] = 0;
   out_1544235331201729400[234] = 0;
   out_1544235331201729400[235] = 0;
   out_1544235331201729400[236] = 0;
   out_1544235331201729400[237] = 0;
   out_1544235331201729400[238] = 0;
   out_1544235331201729400[239] = 0;
   out_1544235331201729400[240] = 0;
   out_1544235331201729400[241] = 0;
   out_1544235331201729400[242] = 0;
   out_1544235331201729400[243] = 0;
   out_1544235331201729400[244] = 0;
   out_1544235331201729400[245] = 0;
   out_1544235331201729400[246] = 0;
   out_1544235331201729400[247] = 1;
   out_1544235331201729400[248] = 0;
   out_1544235331201729400[249] = 0;
   out_1544235331201729400[250] = 0;
   out_1544235331201729400[251] = 0;
   out_1544235331201729400[252] = 0;
   out_1544235331201729400[253] = 0;
   out_1544235331201729400[254] = 0;
   out_1544235331201729400[255] = 0;
   out_1544235331201729400[256] = 0;
   out_1544235331201729400[257] = 0;
   out_1544235331201729400[258] = 0;
   out_1544235331201729400[259] = 0;
   out_1544235331201729400[260] = 0;
   out_1544235331201729400[261] = 0;
   out_1544235331201729400[262] = 0;
   out_1544235331201729400[263] = 0;
   out_1544235331201729400[264] = 0;
   out_1544235331201729400[265] = 0;
   out_1544235331201729400[266] = 1;
   out_1544235331201729400[267] = 0;
   out_1544235331201729400[268] = 0;
   out_1544235331201729400[269] = 0;
   out_1544235331201729400[270] = 0;
   out_1544235331201729400[271] = 0;
   out_1544235331201729400[272] = 0;
   out_1544235331201729400[273] = 0;
   out_1544235331201729400[274] = 0;
   out_1544235331201729400[275] = 0;
   out_1544235331201729400[276] = 0;
   out_1544235331201729400[277] = 0;
   out_1544235331201729400[278] = 0;
   out_1544235331201729400[279] = 0;
   out_1544235331201729400[280] = 0;
   out_1544235331201729400[281] = 0;
   out_1544235331201729400[282] = 0;
   out_1544235331201729400[283] = 0;
   out_1544235331201729400[284] = 0;
   out_1544235331201729400[285] = 1;
   out_1544235331201729400[286] = 0;
   out_1544235331201729400[287] = 0;
   out_1544235331201729400[288] = 0;
   out_1544235331201729400[289] = 0;
   out_1544235331201729400[290] = 0;
   out_1544235331201729400[291] = 0;
   out_1544235331201729400[292] = 0;
   out_1544235331201729400[293] = 0;
   out_1544235331201729400[294] = 0;
   out_1544235331201729400[295] = 0;
   out_1544235331201729400[296] = 0;
   out_1544235331201729400[297] = 0;
   out_1544235331201729400[298] = 0;
   out_1544235331201729400[299] = 0;
   out_1544235331201729400[300] = 0;
   out_1544235331201729400[301] = 0;
   out_1544235331201729400[302] = 0;
   out_1544235331201729400[303] = 0;
   out_1544235331201729400[304] = 1;
   out_1544235331201729400[305] = 0;
   out_1544235331201729400[306] = 0;
   out_1544235331201729400[307] = 0;
   out_1544235331201729400[308] = 0;
   out_1544235331201729400[309] = 0;
   out_1544235331201729400[310] = 0;
   out_1544235331201729400[311] = 0;
   out_1544235331201729400[312] = 0;
   out_1544235331201729400[313] = 0;
   out_1544235331201729400[314] = 0;
   out_1544235331201729400[315] = 0;
   out_1544235331201729400[316] = 0;
   out_1544235331201729400[317] = 0;
   out_1544235331201729400[318] = 0;
   out_1544235331201729400[319] = 0;
   out_1544235331201729400[320] = 0;
   out_1544235331201729400[321] = 0;
   out_1544235331201729400[322] = 0;
   out_1544235331201729400[323] = 1;
}
void h_4(double *state, double *unused, double *out_7422220333621999821) {
   out_7422220333621999821[0] = state[6] + state[9];
   out_7422220333621999821[1] = state[7] + state[10];
   out_7422220333621999821[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3588611903175633939) {
   out_3588611903175633939[0] = 0;
   out_3588611903175633939[1] = 0;
   out_3588611903175633939[2] = 0;
   out_3588611903175633939[3] = 0;
   out_3588611903175633939[4] = 0;
   out_3588611903175633939[5] = 0;
   out_3588611903175633939[6] = 1;
   out_3588611903175633939[7] = 0;
   out_3588611903175633939[8] = 0;
   out_3588611903175633939[9] = 1;
   out_3588611903175633939[10] = 0;
   out_3588611903175633939[11] = 0;
   out_3588611903175633939[12] = 0;
   out_3588611903175633939[13] = 0;
   out_3588611903175633939[14] = 0;
   out_3588611903175633939[15] = 0;
   out_3588611903175633939[16] = 0;
   out_3588611903175633939[17] = 0;
   out_3588611903175633939[18] = 0;
   out_3588611903175633939[19] = 0;
   out_3588611903175633939[20] = 0;
   out_3588611903175633939[21] = 0;
   out_3588611903175633939[22] = 0;
   out_3588611903175633939[23] = 0;
   out_3588611903175633939[24] = 0;
   out_3588611903175633939[25] = 1;
   out_3588611903175633939[26] = 0;
   out_3588611903175633939[27] = 0;
   out_3588611903175633939[28] = 1;
   out_3588611903175633939[29] = 0;
   out_3588611903175633939[30] = 0;
   out_3588611903175633939[31] = 0;
   out_3588611903175633939[32] = 0;
   out_3588611903175633939[33] = 0;
   out_3588611903175633939[34] = 0;
   out_3588611903175633939[35] = 0;
   out_3588611903175633939[36] = 0;
   out_3588611903175633939[37] = 0;
   out_3588611903175633939[38] = 0;
   out_3588611903175633939[39] = 0;
   out_3588611903175633939[40] = 0;
   out_3588611903175633939[41] = 0;
   out_3588611903175633939[42] = 0;
   out_3588611903175633939[43] = 0;
   out_3588611903175633939[44] = 1;
   out_3588611903175633939[45] = 0;
   out_3588611903175633939[46] = 0;
   out_3588611903175633939[47] = 1;
   out_3588611903175633939[48] = 0;
   out_3588611903175633939[49] = 0;
   out_3588611903175633939[50] = 0;
   out_3588611903175633939[51] = 0;
   out_3588611903175633939[52] = 0;
   out_3588611903175633939[53] = 0;
}
void h_10(double *state, double *unused, double *out_3257093355086562935) {
   out_3257093355086562935[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3257093355086562935[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3257093355086562935[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6247508809991906676) {
   out_6247508809991906676[0] = 0;
   out_6247508809991906676[1] = 9.8100000000000005*cos(state[1]);
   out_6247508809991906676[2] = 0;
   out_6247508809991906676[3] = 0;
   out_6247508809991906676[4] = -state[8];
   out_6247508809991906676[5] = state[7];
   out_6247508809991906676[6] = 0;
   out_6247508809991906676[7] = state[5];
   out_6247508809991906676[8] = -state[4];
   out_6247508809991906676[9] = 0;
   out_6247508809991906676[10] = 0;
   out_6247508809991906676[11] = 0;
   out_6247508809991906676[12] = 1;
   out_6247508809991906676[13] = 0;
   out_6247508809991906676[14] = 0;
   out_6247508809991906676[15] = 1;
   out_6247508809991906676[16] = 0;
   out_6247508809991906676[17] = 0;
   out_6247508809991906676[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6247508809991906676[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6247508809991906676[20] = 0;
   out_6247508809991906676[21] = state[8];
   out_6247508809991906676[22] = 0;
   out_6247508809991906676[23] = -state[6];
   out_6247508809991906676[24] = -state[5];
   out_6247508809991906676[25] = 0;
   out_6247508809991906676[26] = state[3];
   out_6247508809991906676[27] = 0;
   out_6247508809991906676[28] = 0;
   out_6247508809991906676[29] = 0;
   out_6247508809991906676[30] = 0;
   out_6247508809991906676[31] = 1;
   out_6247508809991906676[32] = 0;
   out_6247508809991906676[33] = 0;
   out_6247508809991906676[34] = 1;
   out_6247508809991906676[35] = 0;
   out_6247508809991906676[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6247508809991906676[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6247508809991906676[38] = 0;
   out_6247508809991906676[39] = -state[7];
   out_6247508809991906676[40] = state[6];
   out_6247508809991906676[41] = 0;
   out_6247508809991906676[42] = state[4];
   out_6247508809991906676[43] = -state[3];
   out_6247508809991906676[44] = 0;
   out_6247508809991906676[45] = 0;
   out_6247508809991906676[46] = 0;
   out_6247508809991906676[47] = 0;
   out_6247508809991906676[48] = 0;
   out_6247508809991906676[49] = 0;
   out_6247508809991906676[50] = 1;
   out_6247508809991906676[51] = 0;
   out_6247508809991906676[52] = 0;
   out_6247508809991906676[53] = 1;
}
void h_13(double *state, double *unused, double *out_980619810861774141) {
   out_980619810861774141[0] = state[3];
   out_980619810861774141[1] = state[4];
   out_980619810861774141[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7247500962217216748) {
   out_7247500962217216748[0] = 0;
   out_7247500962217216748[1] = 0;
   out_7247500962217216748[2] = 0;
   out_7247500962217216748[3] = 1;
   out_7247500962217216748[4] = 0;
   out_7247500962217216748[5] = 0;
   out_7247500962217216748[6] = 0;
   out_7247500962217216748[7] = 0;
   out_7247500962217216748[8] = 0;
   out_7247500962217216748[9] = 0;
   out_7247500962217216748[10] = 0;
   out_7247500962217216748[11] = 0;
   out_7247500962217216748[12] = 0;
   out_7247500962217216748[13] = 0;
   out_7247500962217216748[14] = 0;
   out_7247500962217216748[15] = 0;
   out_7247500962217216748[16] = 0;
   out_7247500962217216748[17] = 0;
   out_7247500962217216748[18] = 0;
   out_7247500962217216748[19] = 0;
   out_7247500962217216748[20] = 0;
   out_7247500962217216748[21] = 0;
   out_7247500962217216748[22] = 1;
   out_7247500962217216748[23] = 0;
   out_7247500962217216748[24] = 0;
   out_7247500962217216748[25] = 0;
   out_7247500962217216748[26] = 0;
   out_7247500962217216748[27] = 0;
   out_7247500962217216748[28] = 0;
   out_7247500962217216748[29] = 0;
   out_7247500962217216748[30] = 0;
   out_7247500962217216748[31] = 0;
   out_7247500962217216748[32] = 0;
   out_7247500962217216748[33] = 0;
   out_7247500962217216748[34] = 0;
   out_7247500962217216748[35] = 0;
   out_7247500962217216748[36] = 0;
   out_7247500962217216748[37] = 0;
   out_7247500962217216748[38] = 0;
   out_7247500962217216748[39] = 0;
   out_7247500962217216748[40] = 0;
   out_7247500962217216748[41] = 1;
   out_7247500962217216748[42] = 0;
   out_7247500962217216748[43] = 0;
   out_7247500962217216748[44] = 0;
   out_7247500962217216748[45] = 0;
   out_7247500962217216748[46] = 0;
   out_7247500962217216748[47] = 0;
   out_7247500962217216748[48] = 0;
   out_7247500962217216748[49] = 0;
   out_7247500962217216748[50] = 0;
   out_7247500962217216748[51] = 0;
   out_7247500962217216748[52] = 0;
   out_7247500962217216748[53] = 0;
}
void h_14(double *state, double *unused, double *out_7622559805008122055) {
   out_7622559805008122055[0] = state[6];
   out_7622559805008122055[1] = state[7];
   out_7622559805008122055[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7551852759515118468) {
   out_7551852759515118468[0] = 0;
   out_7551852759515118468[1] = 0;
   out_7551852759515118468[2] = 0;
   out_7551852759515118468[3] = 0;
   out_7551852759515118468[4] = 0;
   out_7551852759515118468[5] = 0;
   out_7551852759515118468[6] = 1;
   out_7551852759515118468[7] = 0;
   out_7551852759515118468[8] = 0;
   out_7551852759515118468[9] = 0;
   out_7551852759515118468[10] = 0;
   out_7551852759515118468[11] = 0;
   out_7551852759515118468[12] = 0;
   out_7551852759515118468[13] = 0;
   out_7551852759515118468[14] = 0;
   out_7551852759515118468[15] = 0;
   out_7551852759515118468[16] = 0;
   out_7551852759515118468[17] = 0;
   out_7551852759515118468[18] = 0;
   out_7551852759515118468[19] = 0;
   out_7551852759515118468[20] = 0;
   out_7551852759515118468[21] = 0;
   out_7551852759515118468[22] = 0;
   out_7551852759515118468[23] = 0;
   out_7551852759515118468[24] = 0;
   out_7551852759515118468[25] = 1;
   out_7551852759515118468[26] = 0;
   out_7551852759515118468[27] = 0;
   out_7551852759515118468[28] = 0;
   out_7551852759515118468[29] = 0;
   out_7551852759515118468[30] = 0;
   out_7551852759515118468[31] = 0;
   out_7551852759515118468[32] = 0;
   out_7551852759515118468[33] = 0;
   out_7551852759515118468[34] = 0;
   out_7551852759515118468[35] = 0;
   out_7551852759515118468[36] = 0;
   out_7551852759515118468[37] = 0;
   out_7551852759515118468[38] = 0;
   out_7551852759515118468[39] = 0;
   out_7551852759515118468[40] = 0;
   out_7551852759515118468[41] = 0;
   out_7551852759515118468[42] = 0;
   out_7551852759515118468[43] = 0;
   out_7551852759515118468[44] = 1;
   out_7551852759515118468[45] = 0;
   out_7551852759515118468[46] = 0;
   out_7551852759515118468[47] = 0;
   out_7551852759515118468[48] = 0;
   out_7551852759515118468[49] = 0;
   out_7551852759515118468[50] = 0;
   out_7551852759515118468[51] = 0;
   out_7551852759515118468[52] = 0;
   out_7551852759515118468[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_4765281528706917766) {
  err_fun(nom_x, delta_x, out_4765281528706917766);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4205603010112746157) {
  inv_err_fun(nom_x, true_x, out_4205603010112746157);
}
void pose_H_mod_fun(double *state, double *out_6862833981966583192) {
  H_mod_fun(state, out_6862833981966583192);
}
void pose_f_fun(double *state, double dt, double *out_4045355497214314262) {
  f_fun(state,  dt, out_4045355497214314262);
}
void pose_F_fun(double *state, double dt, double *out_1544235331201729400) {
  F_fun(state,  dt, out_1544235331201729400);
}
void pose_h_4(double *state, double *unused, double *out_7422220333621999821) {
  h_4(state, unused, out_7422220333621999821);
}
void pose_H_4(double *state, double *unused, double *out_3588611903175633939) {
  H_4(state, unused, out_3588611903175633939);
}
void pose_h_10(double *state, double *unused, double *out_3257093355086562935) {
  h_10(state, unused, out_3257093355086562935);
}
void pose_H_10(double *state, double *unused, double *out_6247508809991906676) {
  H_10(state, unused, out_6247508809991906676);
}
void pose_h_13(double *state, double *unused, double *out_980619810861774141) {
  h_13(state, unused, out_980619810861774141);
}
void pose_H_13(double *state, double *unused, double *out_7247500962217216748) {
  H_13(state, unused, out_7247500962217216748);
}
void pose_h_14(double *state, double *unused, double *out_7622559805008122055) {
  h_14(state, unused, out_7622559805008122055);
}
void pose_H_14(double *state, double *unused, double *out_7551852759515118468) {
  H_14(state, unused, out_7551852759515118468);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
