#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_5242572160345441497) {
   out_5242572160345441497[0] = delta_x[0] + nom_x[0];
   out_5242572160345441497[1] = delta_x[1] + nom_x[1];
   out_5242572160345441497[2] = delta_x[2] + nom_x[2];
   out_5242572160345441497[3] = delta_x[3] + nom_x[3];
   out_5242572160345441497[4] = delta_x[4] + nom_x[4];
   out_5242572160345441497[5] = delta_x[5] + nom_x[5];
   out_5242572160345441497[6] = delta_x[6] + nom_x[6];
   out_5242572160345441497[7] = delta_x[7] + nom_x[7];
   out_5242572160345441497[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4003759806793069718) {
   out_4003759806793069718[0] = -nom_x[0] + true_x[0];
   out_4003759806793069718[1] = -nom_x[1] + true_x[1];
   out_4003759806793069718[2] = -nom_x[2] + true_x[2];
   out_4003759806793069718[3] = -nom_x[3] + true_x[3];
   out_4003759806793069718[4] = -nom_x[4] + true_x[4];
   out_4003759806793069718[5] = -nom_x[5] + true_x[5];
   out_4003759806793069718[6] = -nom_x[6] + true_x[6];
   out_4003759806793069718[7] = -nom_x[7] + true_x[7];
   out_4003759806793069718[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_442274075054876013) {
   out_442274075054876013[0] = 1.0;
   out_442274075054876013[1] = 0.0;
   out_442274075054876013[2] = 0.0;
   out_442274075054876013[3] = 0.0;
   out_442274075054876013[4] = 0.0;
   out_442274075054876013[5] = 0.0;
   out_442274075054876013[6] = 0.0;
   out_442274075054876013[7] = 0.0;
   out_442274075054876013[8] = 0.0;
   out_442274075054876013[9] = 0.0;
   out_442274075054876013[10] = 1.0;
   out_442274075054876013[11] = 0.0;
   out_442274075054876013[12] = 0.0;
   out_442274075054876013[13] = 0.0;
   out_442274075054876013[14] = 0.0;
   out_442274075054876013[15] = 0.0;
   out_442274075054876013[16] = 0.0;
   out_442274075054876013[17] = 0.0;
   out_442274075054876013[18] = 0.0;
   out_442274075054876013[19] = 0.0;
   out_442274075054876013[20] = 1.0;
   out_442274075054876013[21] = 0.0;
   out_442274075054876013[22] = 0.0;
   out_442274075054876013[23] = 0.0;
   out_442274075054876013[24] = 0.0;
   out_442274075054876013[25] = 0.0;
   out_442274075054876013[26] = 0.0;
   out_442274075054876013[27] = 0.0;
   out_442274075054876013[28] = 0.0;
   out_442274075054876013[29] = 0.0;
   out_442274075054876013[30] = 1.0;
   out_442274075054876013[31] = 0.0;
   out_442274075054876013[32] = 0.0;
   out_442274075054876013[33] = 0.0;
   out_442274075054876013[34] = 0.0;
   out_442274075054876013[35] = 0.0;
   out_442274075054876013[36] = 0.0;
   out_442274075054876013[37] = 0.0;
   out_442274075054876013[38] = 0.0;
   out_442274075054876013[39] = 0.0;
   out_442274075054876013[40] = 1.0;
   out_442274075054876013[41] = 0.0;
   out_442274075054876013[42] = 0.0;
   out_442274075054876013[43] = 0.0;
   out_442274075054876013[44] = 0.0;
   out_442274075054876013[45] = 0.0;
   out_442274075054876013[46] = 0.0;
   out_442274075054876013[47] = 0.0;
   out_442274075054876013[48] = 0.0;
   out_442274075054876013[49] = 0.0;
   out_442274075054876013[50] = 1.0;
   out_442274075054876013[51] = 0.0;
   out_442274075054876013[52] = 0.0;
   out_442274075054876013[53] = 0.0;
   out_442274075054876013[54] = 0.0;
   out_442274075054876013[55] = 0.0;
   out_442274075054876013[56] = 0.0;
   out_442274075054876013[57] = 0.0;
   out_442274075054876013[58] = 0.0;
   out_442274075054876013[59] = 0.0;
   out_442274075054876013[60] = 1.0;
   out_442274075054876013[61] = 0.0;
   out_442274075054876013[62] = 0.0;
   out_442274075054876013[63] = 0.0;
   out_442274075054876013[64] = 0.0;
   out_442274075054876013[65] = 0.0;
   out_442274075054876013[66] = 0.0;
   out_442274075054876013[67] = 0.0;
   out_442274075054876013[68] = 0.0;
   out_442274075054876013[69] = 0.0;
   out_442274075054876013[70] = 1.0;
   out_442274075054876013[71] = 0.0;
   out_442274075054876013[72] = 0.0;
   out_442274075054876013[73] = 0.0;
   out_442274075054876013[74] = 0.0;
   out_442274075054876013[75] = 0.0;
   out_442274075054876013[76] = 0.0;
   out_442274075054876013[77] = 0.0;
   out_442274075054876013[78] = 0.0;
   out_442274075054876013[79] = 0.0;
   out_442274075054876013[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4574303913054946311) {
   out_4574303913054946311[0] = state[0];
   out_4574303913054946311[1] = state[1];
   out_4574303913054946311[2] = state[2];
   out_4574303913054946311[3] = state[3];
   out_4574303913054946311[4] = state[4];
   out_4574303913054946311[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_4574303913054946311[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4574303913054946311[7] = state[7];
   out_4574303913054946311[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2653050986533509269) {
   out_2653050986533509269[0] = 1;
   out_2653050986533509269[1] = 0;
   out_2653050986533509269[2] = 0;
   out_2653050986533509269[3] = 0;
   out_2653050986533509269[4] = 0;
   out_2653050986533509269[5] = 0;
   out_2653050986533509269[6] = 0;
   out_2653050986533509269[7] = 0;
   out_2653050986533509269[8] = 0;
   out_2653050986533509269[9] = 0;
   out_2653050986533509269[10] = 1;
   out_2653050986533509269[11] = 0;
   out_2653050986533509269[12] = 0;
   out_2653050986533509269[13] = 0;
   out_2653050986533509269[14] = 0;
   out_2653050986533509269[15] = 0;
   out_2653050986533509269[16] = 0;
   out_2653050986533509269[17] = 0;
   out_2653050986533509269[18] = 0;
   out_2653050986533509269[19] = 0;
   out_2653050986533509269[20] = 1;
   out_2653050986533509269[21] = 0;
   out_2653050986533509269[22] = 0;
   out_2653050986533509269[23] = 0;
   out_2653050986533509269[24] = 0;
   out_2653050986533509269[25] = 0;
   out_2653050986533509269[26] = 0;
   out_2653050986533509269[27] = 0;
   out_2653050986533509269[28] = 0;
   out_2653050986533509269[29] = 0;
   out_2653050986533509269[30] = 1;
   out_2653050986533509269[31] = 0;
   out_2653050986533509269[32] = 0;
   out_2653050986533509269[33] = 0;
   out_2653050986533509269[34] = 0;
   out_2653050986533509269[35] = 0;
   out_2653050986533509269[36] = 0;
   out_2653050986533509269[37] = 0;
   out_2653050986533509269[38] = 0;
   out_2653050986533509269[39] = 0;
   out_2653050986533509269[40] = 1;
   out_2653050986533509269[41] = 0;
   out_2653050986533509269[42] = 0;
   out_2653050986533509269[43] = 0;
   out_2653050986533509269[44] = 0;
   out_2653050986533509269[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_2653050986533509269[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_2653050986533509269[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2653050986533509269[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2653050986533509269[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_2653050986533509269[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_2653050986533509269[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_2653050986533509269[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_2653050986533509269[53] = -9.8100000000000005*dt;
   out_2653050986533509269[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2653050986533509269[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2653050986533509269[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2653050986533509269[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2653050986533509269[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2653050986533509269[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2653050986533509269[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2653050986533509269[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2653050986533509269[62] = 0;
   out_2653050986533509269[63] = 0;
   out_2653050986533509269[64] = 0;
   out_2653050986533509269[65] = 0;
   out_2653050986533509269[66] = 0;
   out_2653050986533509269[67] = 0;
   out_2653050986533509269[68] = 0;
   out_2653050986533509269[69] = 0;
   out_2653050986533509269[70] = 1;
   out_2653050986533509269[71] = 0;
   out_2653050986533509269[72] = 0;
   out_2653050986533509269[73] = 0;
   out_2653050986533509269[74] = 0;
   out_2653050986533509269[75] = 0;
   out_2653050986533509269[76] = 0;
   out_2653050986533509269[77] = 0;
   out_2653050986533509269[78] = 0;
   out_2653050986533509269[79] = 0;
   out_2653050986533509269[80] = 1;
}
void h_25(double *state, double *unused, double *out_7683381357221665682) {
   out_7683381357221665682[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2651744197737520495) {
   out_2651744197737520495[0] = 0;
   out_2651744197737520495[1] = 0;
   out_2651744197737520495[2] = 0;
   out_2651744197737520495[3] = 0;
   out_2651744197737520495[4] = 0;
   out_2651744197737520495[5] = 0;
   out_2651744197737520495[6] = 1;
   out_2651744197737520495[7] = 0;
   out_2651744197737520495[8] = 0;
}
void h_24(double *state, double *unused, double *out_4642159415366022404) {
   out_4642159415366022404[0] = state[4];
   out_4642159415366022404[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6638632173736938800) {
   out_6638632173736938800[0] = 0;
   out_6638632173736938800[1] = 0;
   out_6638632173736938800[2] = 0;
   out_6638632173736938800[3] = 0;
   out_6638632173736938800[4] = 1;
   out_6638632173736938800[5] = 0;
   out_6638632173736938800[6] = 0;
   out_6638632173736938800[7] = 0;
   out_6638632173736938800[8] = 0;
   out_6638632173736938800[9] = 0;
   out_6638632173736938800[10] = 0;
   out_6638632173736938800[11] = 0;
   out_6638632173736938800[12] = 0;
   out_6638632173736938800[13] = 0;
   out_6638632173736938800[14] = 1;
   out_6638632173736938800[15] = 0;
   out_6638632173736938800[16] = 0;
   out_6638632173736938800[17] = 0;
}
void h_30(double *state, double *unused, double *out_720662400938086655) {
   out_720662400938086655[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5170077156244769122) {
   out_5170077156244769122[0] = 0;
   out_5170077156244769122[1] = 0;
   out_5170077156244769122[2] = 0;
   out_5170077156244769122[3] = 0;
   out_5170077156244769122[4] = 1;
   out_5170077156244769122[5] = 0;
   out_5170077156244769122[6] = 0;
   out_5170077156244769122[7] = 0;
   out_5170077156244769122[8] = 0;
}
void h_26(double *state, double *unused, double *out_1166332445874439792) {
   out_1166332445874439792[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1089759121136535729) {
   out_1089759121136535729[0] = 0;
   out_1089759121136535729[1] = 0;
   out_1089759121136535729[2] = 0;
   out_1089759121136535729[3] = 0;
   out_1089759121136535729[4] = 0;
   out_1089759121136535729[5] = 0;
   out_1089759121136535729[6] = 0;
   out_1089759121136535729[7] = 1;
   out_1089759121136535729[8] = 0;
}
void h_27(double *state, double *unused, double *out_5761689448827040289) {
   out_5761689448827040289[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2995313844444344211) {
   out_2995313844444344211[0] = 0;
   out_2995313844444344211[1] = 0;
   out_2995313844444344211[2] = 0;
   out_2995313844444344211[3] = 1;
   out_2995313844444344211[4] = 0;
   out_2995313844444344211[5] = 0;
   out_2995313844444344211[6] = 0;
   out_2995313844444344211[7] = 0;
   out_2995313844444344211[8] = 0;
}
void h_29(double *state, double *unused, double *out_447081400138055082) {
   out_447081400138055082[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5680308500559161306) {
   out_5680308500559161306[0] = 0;
   out_5680308500559161306[1] = 1;
   out_5680308500559161306[2] = 0;
   out_5680308500559161306[3] = 0;
   out_5680308500559161306[4] = 0;
   out_5680308500559161306[5] = 0;
   out_5680308500559161306[6] = 0;
   out_5680308500559161306[7] = 0;
   out_5680308500559161306[8] = 0;
}
void h_28(double *state, double *unused, double *out_7151303659063252673) {
   out_7151303659063252673[0] = state[0];
}
void H_28(double *state, double *unused, double *out_597909483489630732) {
   out_597909483489630732[0] = 1;
   out_597909483489630732[1] = 0;
   out_597909483489630732[2] = 0;
   out_597909483489630732[3] = 0;
   out_597909483489630732[4] = 0;
   out_597909483489630732[5] = 0;
   out_597909483489630732[6] = 0;
   out_597909483489630732[7] = 0;
   out_597909483489630732[8] = 0;
}
void h_31(double *state, double *unused, double *out_7840568025572794827) {
   out_7840568025572794827[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1715967223369887205) {
   out_1715967223369887205[0] = 0;
   out_1715967223369887205[1] = 0;
   out_1715967223369887205[2] = 0;
   out_1715967223369887205[3] = 0;
   out_1715967223369887205[4] = 0;
   out_1715967223369887205[5] = 0;
   out_1715967223369887205[6] = 0;
   out_1715967223369887205[7] = 0;
   out_1715967223369887205[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_5242572160345441497) {
  err_fun(nom_x, delta_x, out_5242572160345441497);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4003759806793069718) {
  inv_err_fun(nom_x, true_x, out_4003759806793069718);
}
void car_H_mod_fun(double *state, double *out_442274075054876013) {
  H_mod_fun(state, out_442274075054876013);
}
void car_f_fun(double *state, double dt, double *out_4574303913054946311) {
  f_fun(state,  dt, out_4574303913054946311);
}
void car_F_fun(double *state, double dt, double *out_2653050986533509269) {
  F_fun(state,  dt, out_2653050986533509269);
}
void car_h_25(double *state, double *unused, double *out_7683381357221665682) {
  h_25(state, unused, out_7683381357221665682);
}
void car_H_25(double *state, double *unused, double *out_2651744197737520495) {
  H_25(state, unused, out_2651744197737520495);
}
void car_h_24(double *state, double *unused, double *out_4642159415366022404) {
  h_24(state, unused, out_4642159415366022404);
}
void car_H_24(double *state, double *unused, double *out_6638632173736938800) {
  H_24(state, unused, out_6638632173736938800);
}
void car_h_30(double *state, double *unused, double *out_720662400938086655) {
  h_30(state, unused, out_720662400938086655);
}
void car_H_30(double *state, double *unused, double *out_5170077156244769122) {
  H_30(state, unused, out_5170077156244769122);
}
void car_h_26(double *state, double *unused, double *out_1166332445874439792) {
  h_26(state, unused, out_1166332445874439792);
}
void car_H_26(double *state, double *unused, double *out_1089759121136535729) {
  H_26(state, unused, out_1089759121136535729);
}
void car_h_27(double *state, double *unused, double *out_5761689448827040289) {
  h_27(state, unused, out_5761689448827040289);
}
void car_H_27(double *state, double *unused, double *out_2995313844444344211) {
  H_27(state, unused, out_2995313844444344211);
}
void car_h_29(double *state, double *unused, double *out_447081400138055082) {
  h_29(state, unused, out_447081400138055082);
}
void car_H_29(double *state, double *unused, double *out_5680308500559161306) {
  H_29(state, unused, out_5680308500559161306);
}
void car_h_28(double *state, double *unused, double *out_7151303659063252673) {
  h_28(state, unused, out_7151303659063252673);
}
void car_H_28(double *state, double *unused, double *out_597909483489630732) {
  H_28(state, unused, out_597909483489630732);
}
void car_h_31(double *state, double *unused, double *out_7840568025572794827) {
  h_31(state, unused, out_7840568025572794827);
}
void car_H_31(double *state, double *unused, double *out_1715967223369887205) {
  H_31(state, unused, out_1715967223369887205);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "mass", car_set_mass },
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
