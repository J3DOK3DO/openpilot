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
void err_fun(double *nom_x, double *delta_x, double *out_597276929745536326) {
   out_597276929745536326[0] = delta_x[0] + nom_x[0];
   out_597276929745536326[1] = delta_x[1] + nom_x[1];
   out_597276929745536326[2] = delta_x[2] + nom_x[2];
   out_597276929745536326[3] = delta_x[3] + nom_x[3];
   out_597276929745536326[4] = delta_x[4] + nom_x[4];
   out_597276929745536326[5] = delta_x[5] + nom_x[5];
   out_597276929745536326[6] = delta_x[6] + nom_x[6];
   out_597276929745536326[7] = delta_x[7] + nom_x[7];
   out_597276929745536326[8] = delta_x[8] + nom_x[8];
   out_597276929745536326[9] = delta_x[9] + nom_x[9];
   out_597276929745536326[10] = delta_x[10] + nom_x[10];
   out_597276929745536326[11] = delta_x[11] + nom_x[11];
   out_597276929745536326[12] = delta_x[12] + nom_x[12];
   out_597276929745536326[13] = delta_x[13] + nom_x[13];
   out_597276929745536326[14] = delta_x[14] + nom_x[14];
   out_597276929745536326[15] = delta_x[15] + nom_x[15];
   out_597276929745536326[16] = delta_x[16] + nom_x[16];
   out_597276929745536326[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8238155437060776193) {
   out_8238155437060776193[0] = -nom_x[0] + true_x[0];
   out_8238155437060776193[1] = -nom_x[1] + true_x[1];
   out_8238155437060776193[2] = -nom_x[2] + true_x[2];
   out_8238155437060776193[3] = -nom_x[3] + true_x[3];
   out_8238155437060776193[4] = -nom_x[4] + true_x[4];
   out_8238155437060776193[5] = -nom_x[5] + true_x[5];
   out_8238155437060776193[6] = -nom_x[6] + true_x[6];
   out_8238155437060776193[7] = -nom_x[7] + true_x[7];
   out_8238155437060776193[8] = -nom_x[8] + true_x[8];
   out_8238155437060776193[9] = -nom_x[9] + true_x[9];
   out_8238155437060776193[10] = -nom_x[10] + true_x[10];
   out_8238155437060776193[11] = -nom_x[11] + true_x[11];
   out_8238155437060776193[12] = -nom_x[12] + true_x[12];
   out_8238155437060776193[13] = -nom_x[13] + true_x[13];
   out_8238155437060776193[14] = -nom_x[14] + true_x[14];
   out_8238155437060776193[15] = -nom_x[15] + true_x[15];
   out_8238155437060776193[16] = -nom_x[16] + true_x[16];
   out_8238155437060776193[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3690947434193556726) {
   out_3690947434193556726[0] = 1.0;
   out_3690947434193556726[1] = 0.0;
   out_3690947434193556726[2] = 0.0;
   out_3690947434193556726[3] = 0.0;
   out_3690947434193556726[4] = 0.0;
   out_3690947434193556726[5] = 0.0;
   out_3690947434193556726[6] = 0.0;
   out_3690947434193556726[7] = 0.0;
   out_3690947434193556726[8] = 0.0;
   out_3690947434193556726[9] = 0.0;
   out_3690947434193556726[10] = 0.0;
   out_3690947434193556726[11] = 0.0;
   out_3690947434193556726[12] = 0.0;
   out_3690947434193556726[13] = 0.0;
   out_3690947434193556726[14] = 0.0;
   out_3690947434193556726[15] = 0.0;
   out_3690947434193556726[16] = 0.0;
   out_3690947434193556726[17] = 0.0;
   out_3690947434193556726[18] = 0.0;
   out_3690947434193556726[19] = 1.0;
   out_3690947434193556726[20] = 0.0;
   out_3690947434193556726[21] = 0.0;
   out_3690947434193556726[22] = 0.0;
   out_3690947434193556726[23] = 0.0;
   out_3690947434193556726[24] = 0.0;
   out_3690947434193556726[25] = 0.0;
   out_3690947434193556726[26] = 0.0;
   out_3690947434193556726[27] = 0.0;
   out_3690947434193556726[28] = 0.0;
   out_3690947434193556726[29] = 0.0;
   out_3690947434193556726[30] = 0.0;
   out_3690947434193556726[31] = 0.0;
   out_3690947434193556726[32] = 0.0;
   out_3690947434193556726[33] = 0.0;
   out_3690947434193556726[34] = 0.0;
   out_3690947434193556726[35] = 0.0;
   out_3690947434193556726[36] = 0.0;
   out_3690947434193556726[37] = 0.0;
   out_3690947434193556726[38] = 1.0;
   out_3690947434193556726[39] = 0.0;
   out_3690947434193556726[40] = 0.0;
   out_3690947434193556726[41] = 0.0;
   out_3690947434193556726[42] = 0.0;
   out_3690947434193556726[43] = 0.0;
   out_3690947434193556726[44] = 0.0;
   out_3690947434193556726[45] = 0.0;
   out_3690947434193556726[46] = 0.0;
   out_3690947434193556726[47] = 0.0;
   out_3690947434193556726[48] = 0.0;
   out_3690947434193556726[49] = 0.0;
   out_3690947434193556726[50] = 0.0;
   out_3690947434193556726[51] = 0.0;
   out_3690947434193556726[52] = 0.0;
   out_3690947434193556726[53] = 0.0;
   out_3690947434193556726[54] = 0.0;
   out_3690947434193556726[55] = 0.0;
   out_3690947434193556726[56] = 0.0;
   out_3690947434193556726[57] = 1.0;
   out_3690947434193556726[58] = 0.0;
   out_3690947434193556726[59] = 0.0;
   out_3690947434193556726[60] = 0.0;
   out_3690947434193556726[61] = 0.0;
   out_3690947434193556726[62] = 0.0;
   out_3690947434193556726[63] = 0.0;
   out_3690947434193556726[64] = 0.0;
   out_3690947434193556726[65] = 0.0;
   out_3690947434193556726[66] = 0.0;
   out_3690947434193556726[67] = 0.0;
   out_3690947434193556726[68] = 0.0;
   out_3690947434193556726[69] = 0.0;
   out_3690947434193556726[70] = 0.0;
   out_3690947434193556726[71] = 0.0;
   out_3690947434193556726[72] = 0.0;
   out_3690947434193556726[73] = 0.0;
   out_3690947434193556726[74] = 0.0;
   out_3690947434193556726[75] = 0.0;
   out_3690947434193556726[76] = 1.0;
   out_3690947434193556726[77] = 0.0;
   out_3690947434193556726[78] = 0.0;
   out_3690947434193556726[79] = 0.0;
   out_3690947434193556726[80] = 0.0;
   out_3690947434193556726[81] = 0.0;
   out_3690947434193556726[82] = 0.0;
   out_3690947434193556726[83] = 0.0;
   out_3690947434193556726[84] = 0.0;
   out_3690947434193556726[85] = 0.0;
   out_3690947434193556726[86] = 0.0;
   out_3690947434193556726[87] = 0.0;
   out_3690947434193556726[88] = 0.0;
   out_3690947434193556726[89] = 0.0;
   out_3690947434193556726[90] = 0.0;
   out_3690947434193556726[91] = 0.0;
   out_3690947434193556726[92] = 0.0;
   out_3690947434193556726[93] = 0.0;
   out_3690947434193556726[94] = 0.0;
   out_3690947434193556726[95] = 1.0;
   out_3690947434193556726[96] = 0.0;
   out_3690947434193556726[97] = 0.0;
   out_3690947434193556726[98] = 0.0;
   out_3690947434193556726[99] = 0.0;
   out_3690947434193556726[100] = 0.0;
   out_3690947434193556726[101] = 0.0;
   out_3690947434193556726[102] = 0.0;
   out_3690947434193556726[103] = 0.0;
   out_3690947434193556726[104] = 0.0;
   out_3690947434193556726[105] = 0.0;
   out_3690947434193556726[106] = 0.0;
   out_3690947434193556726[107] = 0.0;
   out_3690947434193556726[108] = 0.0;
   out_3690947434193556726[109] = 0.0;
   out_3690947434193556726[110] = 0.0;
   out_3690947434193556726[111] = 0.0;
   out_3690947434193556726[112] = 0.0;
   out_3690947434193556726[113] = 0.0;
   out_3690947434193556726[114] = 1.0;
   out_3690947434193556726[115] = 0.0;
   out_3690947434193556726[116] = 0.0;
   out_3690947434193556726[117] = 0.0;
   out_3690947434193556726[118] = 0.0;
   out_3690947434193556726[119] = 0.0;
   out_3690947434193556726[120] = 0.0;
   out_3690947434193556726[121] = 0.0;
   out_3690947434193556726[122] = 0.0;
   out_3690947434193556726[123] = 0.0;
   out_3690947434193556726[124] = 0.0;
   out_3690947434193556726[125] = 0.0;
   out_3690947434193556726[126] = 0.0;
   out_3690947434193556726[127] = 0.0;
   out_3690947434193556726[128] = 0.0;
   out_3690947434193556726[129] = 0.0;
   out_3690947434193556726[130] = 0.0;
   out_3690947434193556726[131] = 0.0;
   out_3690947434193556726[132] = 0.0;
   out_3690947434193556726[133] = 1.0;
   out_3690947434193556726[134] = 0.0;
   out_3690947434193556726[135] = 0.0;
   out_3690947434193556726[136] = 0.0;
   out_3690947434193556726[137] = 0.0;
   out_3690947434193556726[138] = 0.0;
   out_3690947434193556726[139] = 0.0;
   out_3690947434193556726[140] = 0.0;
   out_3690947434193556726[141] = 0.0;
   out_3690947434193556726[142] = 0.0;
   out_3690947434193556726[143] = 0.0;
   out_3690947434193556726[144] = 0.0;
   out_3690947434193556726[145] = 0.0;
   out_3690947434193556726[146] = 0.0;
   out_3690947434193556726[147] = 0.0;
   out_3690947434193556726[148] = 0.0;
   out_3690947434193556726[149] = 0.0;
   out_3690947434193556726[150] = 0.0;
   out_3690947434193556726[151] = 0.0;
   out_3690947434193556726[152] = 1.0;
   out_3690947434193556726[153] = 0.0;
   out_3690947434193556726[154] = 0.0;
   out_3690947434193556726[155] = 0.0;
   out_3690947434193556726[156] = 0.0;
   out_3690947434193556726[157] = 0.0;
   out_3690947434193556726[158] = 0.0;
   out_3690947434193556726[159] = 0.0;
   out_3690947434193556726[160] = 0.0;
   out_3690947434193556726[161] = 0.0;
   out_3690947434193556726[162] = 0.0;
   out_3690947434193556726[163] = 0.0;
   out_3690947434193556726[164] = 0.0;
   out_3690947434193556726[165] = 0.0;
   out_3690947434193556726[166] = 0.0;
   out_3690947434193556726[167] = 0.0;
   out_3690947434193556726[168] = 0.0;
   out_3690947434193556726[169] = 0.0;
   out_3690947434193556726[170] = 0.0;
   out_3690947434193556726[171] = 1.0;
   out_3690947434193556726[172] = 0.0;
   out_3690947434193556726[173] = 0.0;
   out_3690947434193556726[174] = 0.0;
   out_3690947434193556726[175] = 0.0;
   out_3690947434193556726[176] = 0.0;
   out_3690947434193556726[177] = 0.0;
   out_3690947434193556726[178] = 0.0;
   out_3690947434193556726[179] = 0.0;
   out_3690947434193556726[180] = 0.0;
   out_3690947434193556726[181] = 0.0;
   out_3690947434193556726[182] = 0.0;
   out_3690947434193556726[183] = 0.0;
   out_3690947434193556726[184] = 0.0;
   out_3690947434193556726[185] = 0.0;
   out_3690947434193556726[186] = 0.0;
   out_3690947434193556726[187] = 0.0;
   out_3690947434193556726[188] = 0.0;
   out_3690947434193556726[189] = 0.0;
   out_3690947434193556726[190] = 1.0;
   out_3690947434193556726[191] = 0.0;
   out_3690947434193556726[192] = 0.0;
   out_3690947434193556726[193] = 0.0;
   out_3690947434193556726[194] = 0.0;
   out_3690947434193556726[195] = 0.0;
   out_3690947434193556726[196] = 0.0;
   out_3690947434193556726[197] = 0.0;
   out_3690947434193556726[198] = 0.0;
   out_3690947434193556726[199] = 0.0;
   out_3690947434193556726[200] = 0.0;
   out_3690947434193556726[201] = 0.0;
   out_3690947434193556726[202] = 0.0;
   out_3690947434193556726[203] = 0.0;
   out_3690947434193556726[204] = 0.0;
   out_3690947434193556726[205] = 0.0;
   out_3690947434193556726[206] = 0.0;
   out_3690947434193556726[207] = 0.0;
   out_3690947434193556726[208] = 0.0;
   out_3690947434193556726[209] = 1.0;
   out_3690947434193556726[210] = 0.0;
   out_3690947434193556726[211] = 0.0;
   out_3690947434193556726[212] = 0.0;
   out_3690947434193556726[213] = 0.0;
   out_3690947434193556726[214] = 0.0;
   out_3690947434193556726[215] = 0.0;
   out_3690947434193556726[216] = 0.0;
   out_3690947434193556726[217] = 0.0;
   out_3690947434193556726[218] = 0.0;
   out_3690947434193556726[219] = 0.0;
   out_3690947434193556726[220] = 0.0;
   out_3690947434193556726[221] = 0.0;
   out_3690947434193556726[222] = 0.0;
   out_3690947434193556726[223] = 0.0;
   out_3690947434193556726[224] = 0.0;
   out_3690947434193556726[225] = 0.0;
   out_3690947434193556726[226] = 0.0;
   out_3690947434193556726[227] = 0.0;
   out_3690947434193556726[228] = 1.0;
   out_3690947434193556726[229] = 0.0;
   out_3690947434193556726[230] = 0.0;
   out_3690947434193556726[231] = 0.0;
   out_3690947434193556726[232] = 0.0;
   out_3690947434193556726[233] = 0.0;
   out_3690947434193556726[234] = 0.0;
   out_3690947434193556726[235] = 0.0;
   out_3690947434193556726[236] = 0.0;
   out_3690947434193556726[237] = 0.0;
   out_3690947434193556726[238] = 0.0;
   out_3690947434193556726[239] = 0.0;
   out_3690947434193556726[240] = 0.0;
   out_3690947434193556726[241] = 0.0;
   out_3690947434193556726[242] = 0.0;
   out_3690947434193556726[243] = 0.0;
   out_3690947434193556726[244] = 0.0;
   out_3690947434193556726[245] = 0.0;
   out_3690947434193556726[246] = 0.0;
   out_3690947434193556726[247] = 1.0;
   out_3690947434193556726[248] = 0.0;
   out_3690947434193556726[249] = 0.0;
   out_3690947434193556726[250] = 0.0;
   out_3690947434193556726[251] = 0.0;
   out_3690947434193556726[252] = 0.0;
   out_3690947434193556726[253] = 0.0;
   out_3690947434193556726[254] = 0.0;
   out_3690947434193556726[255] = 0.0;
   out_3690947434193556726[256] = 0.0;
   out_3690947434193556726[257] = 0.0;
   out_3690947434193556726[258] = 0.0;
   out_3690947434193556726[259] = 0.0;
   out_3690947434193556726[260] = 0.0;
   out_3690947434193556726[261] = 0.0;
   out_3690947434193556726[262] = 0.0;
   out_3690947434193556726[263] = 0.0;
   out_3690947434193556726[264] = 0.0;
   out_3690947434193556726[265] = 0.0;
   out_3690947434193556726[266] = 1.0;
   out_3690947434193556726[267] = 0.0;
   out_3690947434193556726[268] = 0.0;
   out_3690947434193556726[269] = 0.0;
   out_3690947434193556726[270] = 0.0;
   out_3690947434193556726[271] = 0.0;
   out_3690947434193556726[272] = 0.0;
   out_3690947434193556726[273] = 0.0;
   out_3690947434193556726[274] = 0.0;
   out_3690947434193556726[275] = 0.0;
   out_3690947434193556726[276] = 0.0;
   out_3690947434193556726[277] = 0.0;
   out_3690947434193556726[278] = 0.0;
   out_3690947434193556726[279] = 0.0;
   out_3690947434193556726[280] = 0.0;
   out_3690947434193556726[281] = 0.0;
   out_3690947434193556726[282] = 0.0;
   out_3690947434193556726[283] = 0.0;
   out_3690947434193556726[284] = 0.0;
   out_3690947434193556726[285] = 1.0;
   out_3690947434193556726[286] = 0.0;
   out_3690947434193556726[287] = 0.0;
   out_3690947434193556726[288] = 0.0;
   out_3690947434193556726[289] = 0.0;
   out_3690947434193556726[290] = 0.0;
   out_3690947434193556726[291] = 0.0;
   out_3690947434193556726[292] = 0.0;
   out_3690947434193556726[293] = 0.0;
   out_3690947434193556726[294] = 0.0;
   out_3690947434193556726[295] = 0.0;
   out_3690947434193556726[296] = 0.0;
   out_3690947434193556726[297] = 0.0;
   out_3690947434193556726[298] = 0.0;
   out_3690947434193556726[299] = 0.0;
   out_3690947434193556726[300] = 0.0;
   out_3690947434193556726[301] = 0.0;
   out_3690947434193556726[302] = 0.0;
   out_3690947434193556726[303] = 0.0;
   out_3690947434193556726[304] = 1.0;
   out_3690947434193556726[305] = 0.0;
   out_3690947434193556726[306] = 0.0;
   out_3690947434193556726[307] = 0.0;
   out_3690947434193556726[308] = 0.0;
   out_3690947434193556726[309] = 0.0;
   out_3690947434193556726[310] = 0.0;
   out_3690947434193556726[311] = 0.0;
   out_3690947434193556726[312] = 0.0;
   out_3690947434193556726[313] = 0.0;
   out_3690947434193556726[314] = 0.0;
   out_3690947434193556726[315] = 0.0;
   out_3690947434193556726[316] = 0.0;
   out_3690947434193556726[317] = 0.0;
   out_3690947434193556726[318] = 0.0;
   out_3690947434193556726[319] = 0.0;
   out_3690947434193556726[320] = 0.0;
   out_3690947434193556726[321] = 0.0;
   out_3690947434193556726[322] = 0.0;
   out_3690947434193556726[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7679153992040332535) {
   out_7679153992040332535[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7679153992040332535[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7679153992040332535[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7679153992040332535[3] = dt*state[12] + state[3];
   out_7679153992040332535[4] = dt*state[13] + state[4];
   out_7679153992040332535[5] = dt*state[14] + state[5];
   out_7679153992040332535[6] = state[6];
   out_7679153992040332535[7] = state[7];
   out_7679153992040332535[8] = state[8];
   out_7679153992040332535[9] = state[9];
   out_7679153992040332535[10] = state[10];
   out_7679153992040332535[11] = state[11];
   out_7679153992040332535[12] = state[12];
   out_7679153992040332535[13] = state[13];
   out_7679153992040332535[14] = state[14];
   out_7679153992040332535[15] = state[15];
   out_7679153992040332535[16] = state[16];
   out_7679153992040332535[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6876896797008317783) {
   out_6876896797008317783[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876896797008317783[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876896797008317783[2] = 0;
   out_6876896797008317783[3] = 0;
   out_6876896797008317783[4] = 0;
   out_6876896797008317783[5] = 0;
   out_6876896797008317783[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876896797008317783[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876896797008317783[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6876896797008317783[9] = 0;
   out_6876896797008317783[10] = 0;
   out_6876896797008317783[11] = 0;
   out_6876896797008317783[12] = 0;
   out_6876896797008317783[13] = 0;
   out_6876896797008317783[14] = 0;
   out_6876896797008317783[15] = 0;
   out_6876896797008317783[16] = 0;
   out_6876896797008317783[17] = 0;
   out_6876896797008317783[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6876896797008317783[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6876896797008317783[20] = 0;
   out_6876896797008317783[21] = 0;
   out_6876896797008317783[22] = 0;
   out_6876896797008317783[23] = 0;
   out_6876896797008317783[24] = 0;
   out_6876896797008317783[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6876896797008317783[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6876896797008317783[27] = 0;
   out_6876896797008317783[28] = 0;
   out_6876896797008317783[29] = 0;
   out_6876896797008317783[30] = 0;
   out_6876896797008317783[31] = 0;
   out_6876896797008317783[32] = 0;
   out_6876896797008317783[33] = 0;
   out_6876896797008317783[34] = 0;
   out_6876896797008317783[35] = 0;
   out_6876896797008317783[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876896797008317783[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876896797008317783[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876896797008317783[39] = 0;
   out_6876896797008317783[40] = 0;
   out_6876896797008317783[41] = 0;
   out_6876896797008317783[42] = 0;
   out_6876896797008317783[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876896797008317783[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6876896797008317783[45] = 0;
   out_6876896797008317783[46] = 0;
   out_6876896797008317783[47] = 0;
   out_6876896797008317783[48] = 0;
   out_6876896797008317783[49] = 0;
   out_6876896797008317783[50] = 0;
   out_6876896797008317783[51] = 0;
   out_6876896797008317783[52] = 0;
   out_6876896797008317783[53] = 0;
   out_6876896797008317783[54] = 0;
   out_6876896797008317783[55] = 0;
   out_6876896797008317783[56] = 0;
   out_6876896797008317783[57] = 1;
   out_6876896797008317783[58] = 0;
   out_6876896797008317783[59] = 0;
   out_6876896797008317783[60] = 0;
   out_6876896797008317783[61] = 0;
   out_6876896797008317783[62] = 0;
   out_6876896797008317783[63] = 0;
   out_6876896797008317783[64] = 0;
   out_6876896797008317783[65] = 0;
   out_6876896797008317783[66] = dt;
   out_6876896797008317783[67] = 0;
   out_6876896797008317783[68] = 0;
   out_6876896797008317783[69] = 0;
   out_6876896797008317783[70] = 0;
   out_6876896797008317783[71] = 0;
   out_6876896797008317783[72] = 0;
   out_6876896797008317783[73] = 0;
   out_6876896797008317783[74] = 0;
   out_6876896797008317783[75] = 0;
   out_6876896797008317783[76] = 1;
   out_6876896797008317783[77] = 0;
   out_6876896797008317783[78] = 0;
   out_6876896797008317783[79] = 0;
   out_6876896797008317783[80] = 0;
   out_6876896797008317783[81] = 0;
   out_6876896797008317783[82] = 0;
   out_6876896797008317783[83] = 0;
   out_6876896797008317783[84] = 0;
   out_6876896797008317783[85] = dt;
   out_6876896797008317783[86] = 0;
   out_6876896797008317783[87] = 0;
   out_6876896797008317783[88] = 0;
   out_6876896797008317783[89] = 0;
   out_6876896797008317783[90] = 0;
   out_6876896797008317783[91] = 0;
   out_6876896797008317783[92] = 0;
   out_6876896797008317783[93] = 0;
   out_6876896797008317783[94] = 0;
   out_6876896797008317783[95] = 1;
   out_6876896797008317783[96] = 0;
   out_6876896797008317783[97] = 0;
   out_6876896797008317783[98] = 0;
   out_6876896797008317783[99] = 0;
   out_6876896797008317783[100] = 0;
   out_6876896797008317783[101] = 0;
   out_6876896797008317783[102] = 0;
   out_6876896797008317783[103] = 0;
   out_6876896797008317783[104] = dt;
   out_6876896797008317783[105] = 0;
   out_6876896797008317783[106] = 0;
   out_6876896797008317783[107] = 0;
   out_6876896797008317783[108] = 0;
   out_6876896797008317783[109] = 0;
   out_6876896797008317783[110] = 0;
   out_6876896797008317783[111] = 0;
   out_6876896797008317783[112] = 0;
   out_6876896797008317783[113] = 0;
   out_6876896797008317783[114] = 1;
   out_6876896797008317783[115] = 0;
   out_6876896797008317783[116] = 0;
   out_6876896797008317783[117] = 0;
   out_6876896797008317783[118] = 0;
   out_6876896797008317783[119] = 0;
   out_6876896797008317783[120] = 0;
   out_6876896797008317783[121] = 0;
   out_6876896797008317783[122] = 0;
   out_6876896797008317783[123] = 0;
   out_6876896797008317783[124] = 0;
   out_6876896797008317783[125] = 0;
   out_6876896797008317783[126] = 0;
   out_6876896797008317783[127] = 0;
   out_6876896797008317783[128] = 0;
   out_6876896797008317783[129] = 0;
   out_6876896797008317783[130] = 0;
   out_6876896797008317783[131] = 0;
   out_6876896797008317783[132] = 0;
   out_6876896797008317783[133] = 1;
   out_6876896797008317783[134] = 0;
   out_6876896797008317783[135] = 0;
   out_6876896797008317783[136] = 0;
   out_6876896797008317783[137] = 0;
   out_6876896797008317783[138] = 0;
   out_6876896797008317783[139] = 0;
   out_6876896797008317783[140] = 0;
   out_6876896797008317783[141] = 0;
   out_6876896797008317783[142] = 0;
   out_6876896797008317783[143] = 0;
   out_6876896797008317783[144] = 0;
   out_6876896797008317783[145] = 0;
   out_6876896797008317783[146] = 0;
   out_6876896797008317783[147] = 0;
   out_6876896797008317783[148] = 0;
   out_6876896797008317783[149] = 0;
   out_6876896797008317783[150] = 0;
   out_6876896797008317783[151] = 0;
   out_6876896797008317783[152] = 1;
   out_6876896797008317783[153] = 0;
   out_6876896797008317783[154] = 0;
   out_6876896797008317783[155] = 0;
   out_6876896797008317783[156] = 0;
   out_6876896797008317783[157] = 0;
   out_6876896797008317783[158] = 0;
   out_6876896797008317783[159] = 0;
   out_6876896797008317783[160] = 0;
   out_6876896797008317783[161] = 0;
   out_6876896797008317783[162] = 0;
   out_6876896797008317783[163] = 0;
   out_6876896797008317783[164] = 0;
   out_6876896797008317783[165] = 0;
   out_6876896797008317783[166] = 0;
   out_6876896797008317783[167] = 0;
   out_6876896797008317783[168] = 0;
   out_6876896797008317783[169] = 0;
   out_6876896797008317783[170] = 0;
   out_6876896797008317783[171] = 1;
   out_6876896797008317783[172] = 0;
   out_6876896797008317783[173] = 0;
   out_6876896797008317783[174] = 0;
   out_6876896797008317783[175] = 0;
   out_6876896797008317783[176] = 0;
   out_6876896797008317783[177] = 0;
   out_6876896797008317783[178] = 0;
   out_6876896797008317783[179] = 0;
   out_6876896797008317783[180] = 0;
   out_6876896797008317783[181] = 0;
   out_6876896797008317783[182] = 0;
   out_6876896797008317783[183] = 0;
   out_6876896797008317783[184] = 0;
   out_6876896797008317783[185] = 0;
   out_6876896797008317783[186] = 0;
   out_6876896797008317783[187] = 0;
   out_6876896797008317783[188] = 0;
   out_6876896797008317783[189] = 0;
   out_6876896797008317783[190] = 1;
   out_6876896797008317783[191] = 0;
   out_6876896797008317783[192] = 0;
   out_6876896797008317783[193] = 0;
   out_6876896797008317783[194] = 0;
   out_6876896797008317783[195] = 0;
   out_6876896797008317783[196] = 0;
   out_6876896797008317783[197] = 0;
   out_6876896797008317783[198] = 0;
   out_6876896797008317783[199] = 0;
   out_6876896797008317783[200] = 0;
   out_6876896797008317783[201] = 0;
   out_6876896797008317783[202] = 0;
   out_6876896797008317783[203] = 0;
   out_6876896797008317783[204] = 0;
   out_6876896797008317783[205] = 0;
   out_6876896797008317783[206] = 0;
   out_6876896797008317783[207] = 0;
   out_6876896797008317783[208] = 0;
   out_6876896797008317783[209] = 1;
   out_6876896797008317783[210] = 0;
   out_6876896797008317783[211] = 0;
   out_6876896797008317783[212] = 0;
   out_6876896797008317783[213] = 0;
   out_6876896797008317783[214] = 0;
   out_6876896797008317783[215] = 0;
   out_6876896797008317783[216] = 0;
   out_6876896797008317783[217] = 0;
   out_6876896797008317783[218] = 0;
   out_6876896797008317783[219] = 0;
   out_6876896797008317783[220] = 0;
   out_6876896797008317783[221] = 0;
   out_6876896797008317783[222] = 0;
   out_6876896797008317783[223] = 0;
   out_6876896797008317783[224] = 0;
   out_6876896797008317783[225] = 0;
   out_6876896797008317783[226] = 0;
   out_6876896797008317783[227] = 0;
   out_6876896797008317783[228] = 1;
   out_6876896797008317783[229] = 0;
   out_6876896797008317783[230] = 0;
   out_6876896797008317783[231] = 0;
   out_6876896797008317783[232] = 0;
   out_6876896797008317783[233] = 0;
   out_6876896797008317783[234] = 0;
   out_6876896797008317783[235] = 0;
   out_6876896797008317783[236] = 0;
   out_6876896797008317783[237] = 0;
   out_6876896797008317783[238] = 0;
   out_6876896797008317783[239] = 0;
   out_6876896797008317783[240] = 0;
   out_6876896797008317783[241] = 0;
   out_6876896797008317783[242] = 0;
   out_6876896797008317783[243] = 0;
   out_6876896797008317783[244] = 0;
   out_6876896797008317783[245] = 0;
   out_6876896797008317783[246] = 0;
   out_6876896797008317783[247] = 1;
   out_6876896797008317783[248] = 0;
   out_6876896797008317783[249] = 0;
   out_6876896797008317783[250] = 0;
   out_6876896797008317783[251] = 0;
   out_6876896797008317783[252] = 0;
   out_6876896797008317783[253] = 0;
   out_6876896797008317783[254] = 0;
   out_6876896797008317783[255] = 0;
   out_6876896797008317783[256] = 0;
   out_6876896797008317783[257] = 0;
   out_6876896797008317783[258] = 0;
   out_6876896797008317783[259] = 0;
   out_6876896797008317783[260] = 0;
   out_6876896797008317783[261] = 0;
   out_6876896797008317783[262] = 0;
   out_6876896797008317783[263] = 0;
   out_6876896797008317783[264] = 0;
   out_6876896797008317783[265] = 0;
   out_6876896797008317783[266] = 1;
   out_6876896797008317783[267] = 0;
   out_6876896797008317783[268] = 0;
   out_6876896797008317783[269] = 0;
   out_6876896797008317783[270] = 0;
   out_6876896797008317783[271] = 0;
   out_6876896797008317783[272] = 0;
   out_6876896797008317783[273] = 0;
   out_6876896797008317783[274] = 0;
   out_6876896797008317783[275] = 0;
   out_6876896797008317783[276] = 0;
   out_6876896797008317783[277] = 0;
   out_6876896797008317783[278] = 0;
   out_6876896797008317783[279] = 0;
   out_6876896797008317783[280] = 0;
   out_6876896797008317783[281] = 0;
   out_6876896797008317783[282] = 0;
   out_6876896797008317783[283] = 0;
   out_6876896797008317783[284] = 0;
   out_6876896797008317783[285] = 1;
   out_6876896797008317783[286] = 0;
   out_6876896797008317783[287] = 0;
   out_6876896797008317783[288] = 0;
   out_6876896797008317783[289] = 0;
   out_6876896797008317783[290] = 0;
   out_6876896797008317783[291] = 0;
   out_6876896797008317783[292] = 0;
   out_6876896797008317783[293] = 0;
   out_6876896797008317783[294] = 0;
   out_6876896797008317783[295] = 0;
   out_6876896797008317783[296] = 0;
   out_6876896797008317783[297] = 0;
   out_6876896797008317783[298] = 0;
   out_6876896797008317783[299] = 0;
   out_6876896797008317783[300] = 0;
   out_6876896797008317783[301] = 0;
   out_6876896797008317783[302] = 0;
   out_6876896797008317783[303] = 0;
   out_6876896797008317783[304] = 1;
   out_6876896797008317783[305] = 0;
   out_6876896797008317783[306] = 0;
   out_6876896797008317783[307] = 0;
   out_6876896797008317783[308] = 0;
   out_6876896797008317783[309] = 0;
   out_6876896797008317783[310] = 0;
   out_6876896797008317783[311] = 0;
   out_6876896797008317783[312] = 0;
   out_6876896797008317783[313] = 0;
   out_6876896797008317783[314] = 0;
   out_6876896797008317783[315] = 0;
   out_6876896797008317783[316] = 0;
   out_6876896797008317783[317] = 0;
   out_6876896797008317783[318] = 0;
   out_6876896797008317783[319] = 0;
   out_6876896797008317783[320] = 0;
   out_6876896797008317783[321] = 0;
   out_6876896797008317783[322] = 0;
   out_6876896797008317783[323] = 1;
}
void h_4(double *state, double *unused, double *out_6911347857562458938) {
   out_6911347857562458938[0] = state[6] + state[9];
   out_6911347857562458938[1] = state[7] + state[10];
   out_6911347857562458938[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8907714832764036169) {
   out_8907714832764036169[0] = 0;
   out_8907714832764036169[1] = 0;
   out_8907714832764036169[2] = 0;
   out_8907714832764036169[3] = 0;
   out_8907714832764036169[4] = 0;
   out_8907714832764036169[5] = 0;
   out_8907714832764036169[6] = 1;
   out_8907714832764036169[7] = 0;
   out_8907714832764036169[8] = 0;
   out_8907714832764036169[9] = 1;
   out_8907714832764036169[10] = 0;
   out_8907714832764036169[11] = 0;
   out_8907714832764036169[12] = 0;
   out_8907714832764036169[13] = 0;
   out_8907714832764036169[14] = 0;
   out_8907714832764036169[15] = 0;
   out_8907714832764036169[16] = 0;
   out_8907714832764036169[17] = 0;
   out_8907714832764036169[18] = 0;
   out_8907714832764036169[19] = 0;
   out_8907714832764036169[20] = 0;
   out_8907714832764036169[21] = 0;
   out_8907714832764036169[22] = 0;
   out_8907714832764036169[23] = 0;
   out_8907714832764036169[24] = 0;
   out_8907714832764036169[25] = 1;
   out_8907714832764036169[26] = 0;
   out_8907714832764036169[27] = 0;
   out_8907714832764036169[28] = 1;
   out_8907714832764036169[29] = 0;
   out_8907714832764036169[30] = 0;
   out_8907714832764036169[31] = 0;
   out_8907714832764036169[32] = 0;
   out_8907714832764036169[33] = 0;
   out_8907714832764036169[34] = 0;
   out_8907714832764036169[35] = 0;
   out_8907714832764036169[36] = 0;
   out_8907714832764036169[37] = 0;
   out_8907714832764036169[38] = 0;
   out_8907714832764036169[39] = 0;
   out_8907714832764036169[40] = 0;
   out_8907714832764036169[41] = 0;
   out_8907714832764036169[42] = 0;
   out_8907714832764036169[43] = 0;
   out_8907714832764036169[44] = 1;
   out_8907714832764036169[45] = 0;
   out_8907714832764036169[46] = 0;
   out_8907714832764036169[47] = 1;
   out_8907714832764036169[48] = 0;
   out_8907714832764036169[49] = 0;
   out_8907714832764036169[50] = 0;
   out_8907714832764036169[51] = 0;
   out_8907714832764036169[52] = 0;
   out_8907714832764036169[53] = 0;
}
void h_10(double *state, double *unused, double *out_3735970412487598360) {
   out_3735970412487598360[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3735970412487598360[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3735970412487598360[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3000524419632414502) {
   out_3000524419632414502[0] = 0;
   out_3000524419632414502[1] = 9.8100000000000005*cos(state[1]);
   out_3000524419632414502[2] = 0;
   out_3000524419632414502[3] = 0;
   out_3000524419632414502[4] = -state[8];
   out_3000524419632414502[5] = state[7];
   out_3000524419632414502[6] = 0;
   out_3000524419632414502[7] = state[5];
   out_3000524419632414502[8] = -state[4];
   out_3000524419632414502[9] = 0;
   out_3000524419632414502[10] = 0;
   out_3000524419632414502[11] = 0;
   out_3000524419632414502[12] = 1;
   out_3000524419632414502[13] = 0;
   out_3000524419632414502[14] = 0;
   out_3000524419632414502[15] = 1;
   out_3000524419632414502[16] = 0;
   out_3000524419632414502[17] = 0;
   out_3000524419632414502[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3000524419632414502[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3000524419632414502[20] = 0;
   out_3000524419632414502[21] = state[8];
   out_3000524419632414502[22] = 0;
   out_3000524419632414502[23] = -state[6];
   out_3000524419632414502[24] = -state[5];
   out_3000524419632414502[25] = 0;
   out_3000524419632414502[26] = state[3];
   out_3000524419632414502[27] = 0;
   out_3000524419632414502[28] = 0;
   out_3000524419632414502[29] = 0;
   out_3000524419632414502[30] = 0;
   out_3000524419632414502[31] = 1;
   out_3000524419632414502[32] = 0;
   out_3000524419632414502[33] = 0;
   out_3000524419632414502[34] = 1;
   out_3000524419632414502[35] = 0;
   out_3000524419632414502[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3000524419632414502[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3000524419632414502[38] = 0;
   out_3000524419632414502[39] = -state[7];
   out_3000524419632414502[40] = state[6];
   out_3000524419632414502[41] = 0;
   out_3000524419632414502[42] = state[4];
   out_3000524419632414502[43] = -state[3];
   out_3000524419632414502[44] = 0;
   out_3000524419632414502[45] = 0;
   out_3000524419632414502[46] = 0;
   out_3000524419632414502[47] = 0;
   out_3000524419632414502[48] = 0;
   out_3000524419632414502[49] = 0;
   out_3000524419632414502[50] = 1;
   out_3000524419632414502[51] = 0;
   out_3000524419632414502[52] = 0;
   out_3000524419632414502[53] = 1;
}
void h_13(double *state, double *unused, double *out_8716298189875095141) {
   out_8716298189875095141[0] = state[3];
   out_8716298189875095141[1] = state[4];
   out_8716298189875095141[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6326755415613182646) {
   out_6326755415613182646[0] = 0;
   out_6326755415613182646[1] = 0;
   out_6326755415613182646[2] = 0;
   out_6326755415613182646[3] = 1;
   out_6326755415613182646[4] = 0;
   out_6326755415613182646[5] = 0;
   out_6326755415613182646[6] = 0;
   out_6326755415613182646[7] = 0;
   out_6326755415613182646[8] = 0;
   out_6326755415613182646[9] = 0;
   out_6326755415613182646[10] = 0;
   out_6326755415613182646[11] = 0;
   out_6326755415613182646[12] = 0;
   out_6326755415613182646[13] = 0;
   out_6326755415613182646[14] = 0;
   out_6326755415613182646[15] = 0;
   out_6326755415613182646[16] = 0;
   out_6326755415613182646[17] = 0;
   out_6326755415613182646[18] = 0;
   out_6326755415613182646[19] = 0;
   out_6326755415613182646[20] = 0;
   out_6326755415613182646[21] = 0;
   out_6326755415613182646[22] = 1;
   out_6326755415613182646[23] = 0;
   out_6326755415613182646[24] = 0;
   out_6326755415613182646[25] = 0;
   out_6326755415613182646[26] = 0;
   out_6326755415613182646[27] = 0;
   out_6326755415613182646[28] = 0;
   out_6326755415613182646[29] = 0;
   out_6326755415613182646[30] = 0;
   out_6326755415613182646[31] = 0;
   out_6326755415613182646[32] = 0;
   out_6326755415613182646[33] = 0;
   out_6326755415613182646[34] = 0;
   out_6326755415613182646[35] = 0;
   out_6326755415613182646[36] = 0;
   out_6326755415613182646[37] = 0;
   out_6326755415613182646[38] = 0;
   out_6326755415613182646[39] = 0;
   out_6326755415613182646[40] = 0;
   out_6326755415613182646[41] = 1;
   out_6326755415613182646[42] = 0;
   out_6326755415613182646[43] = 0;
   out_6326755415613182646[44] = 0;
   out_6326755415613182646[45] = 0;
   out_6326755415613182646[46] = 0;
   out_6326755415613182646[47] = 0;
   out_6326755415613182646[48] = 0;
   out_6326755415613182646[49] = 0;
   out_6326755415613182646[50] = 0;
   out_6326755415613182646[51] = 0;
   out_6326755415613182646[52] = 0;
   out_6326755415613182646[53] = 0;
}
void h_14(double *state, double *unused, double *out_5820821620726347277) {
   out_5820821620726347277[0] = state[6];
   out_5820821620726347277[1] = state[7];
   out_5820821620726347277[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5575788384606030918) {
   out_5575788384606030918[0] = 0;
   out_5575788384606030918[1] = 0;
   out_5575788384606030918[2] = 0;
   out_5575788384606030918[3] = 0;
   out_5575788384606030918[4] = 0;
   out_5575788384606030918[5] = 0;
   out_5575788384606030918[6] = 1;
   out_5575788384606030918[7] = 0;
   out_5575788384606030918[8] = 0;
   out_5575788384606030918[9] = 0;
   out_5575788384606030918[10] = 0;
   out_5575788384606030918[11] = 0;
   out_5575788384606030918[12] = 0;
   out_5575788384606030918[13] = 0;
   out_5575788384606030918[14] = 0;
   out_5575788384606030918[15] = 0;
   out_5575788384606030918[16] = 0;
   out_5575788384606030918[17] = 0;
   out_5575788384606030918[18] = 0;
   out_5575788384606030918[19] = 0;
   out_5575788384606030918[20] = 0;
   out_5575788384606030918[21] = 0;
   out_5575788384606030918[22] = 0;
   out_5575788384606030918[23] = 0;
   out_5575788384606030918[24] = 0;
   out_5575788384606030918[25] = 1;
   out_5575788384606030918[26] = 0;
   out_5575788384606030918[27] = 0;
   out_5575788384606030918[28] = 0;
   out_5575788384606030918[29] = 0;
   out_5575788384606030918[30] = 0;
   out_5575788384606030918[31] = 0;
   out_5575788384606030918[32] = 0;
   out_5575788384606030918[33] = 0;
   out_5575788384606030918[34] = 0;
   out_5575788384606030918[35] = 0;
   out_5575788384606030918[36] = 0;
   out_5575788384606030918[37] = 0;
   out_5575788384606030918[38] = 0;
   out_5575788384606030918[39] = 0;
   out_5575788384606030918[40] = 0;
   out_5575788384606030918[41] = 0;
   out_5575788384606030918[42] = 0;
   out_5575788384606030918[43] = 0;
   out_5575788384606030918[44] = 1;
   out_5575788384606030918[45] = 0;
   out_5575788384606030918[46] = 0;
   out_5575788384606030918[47] = 0;
   out_5575788384606030918[48] = 0;
   out_5575788384606030918[49] = 0;
   out_5575788384606030918[50] = 0;
   out_5575788384606030918[51] = 0;
   out_5575788384606030918[52] = 0;
   out_5575788384606030918[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_597276929745536326) {
  err_fun(nom_x, delta_x, out_597276929745536326);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8238155437060776193) {
  inv_err_fun(nom_x, true_x, out_8238155437060776193);
}
void pose_H_mod_fun(double *state, double *out_3690947434193556726) {
  H_mod_fun(state, out_3690947434193556726);
}
void pose_f_fun(double *state, double dt, double *out_7679153992040332535) {
  f_fun(state,  dt, out_7679153992040332535);
}
void pose_F_fun(double *state, double dt, double *out_6876896797008317783) {
  F_fun(state,  dt, out_6876896797008317783);
}
void pose_h_4(double *state, double *unused, double *out_6911347857562458938) {
  h_4(state, unused, out_6911347857562458938);
}
void pose_H_4(double *state, double *unused, double *out_8907714832764036169) {
  H_4(state, unused, out_8907714832764036169);
}
void pose_h_10(double *state, double *unused, double *out_3735970412487598360) {
  h_10(state, unused, out_3735970412487598360);
}
void pose_H_10(double *state, double *unused, double *out_3000524419632414502) {
  H_10(state, unused, out_3000524419632414502);
}
void pose_h_13(double *state, double *unused, double *out_8716298189875095141) {
  h_13(state, unused, out_8716298189875095141);
}
void pose_H_13(double *state, double *unused, double *out_6326755415613182646) {
  H_13(state, unused, out_6326755415613182646);
}
void pose_h_14(double *state, double *unused, double *out_5820821620726347277) {
  h_14(state, unused, out_5820821620726347277);
}
void pose_H_14(double *state, double *unused, double *out_5575788384606030918) {
  H_14(state, unused, out_5575788384606030918);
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
