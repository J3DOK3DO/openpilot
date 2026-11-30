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
void err_fun(double *nom_x, double *delta_x, double *out_797424071113962391) {
   out_797424071113962391[0] = delta_x[0] + nom_x[0];
   out_797424071113962391[1] = delta_x[1] + nom_x[1];
   out_797424071113962391[2] = delta_x[2] + nom_x[2];
   out_797424071113962391[3] = delta_x[3] + nom_x[3];
   out_797424071113962391[4] = delta_x[4] + nom_x[4];
   out_797424071113962391[5] = delta_x[5] + nom_x[5];
   out_797424071113962391[6] = delta_x[6] + nom_x[6];
   out_797424071113962391[7] = delta_x[7] + nom_x[7];
   out_797424071113962391[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3075761681704585398) {
   out_3075761681704585398[0] = -nom_x[0] + true_x[0];
   out_3075761681704585398[1] = -nom_x[1] + true_x[1];
   out_3075761681704585398[2] = -nom_x[2] + true_x[2];
   out_3075761681704585398[3] = -nom_x[3] + true_x[3];
   out_3075761681704585398[4] = -nom_x[4] + true_x[4];
   out_3075761681704585398[5] = -nom_x[5] + true_x[5];
   out_3075761681704585398[6] = -nom_x[6] + true_x[6];
   out_3075761681704585398[7] = -nom_x[7] + true_x[7];
   out_3075761681704585398[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3565707331561062850) {
   out_3565707331561062850[0] = 1.0;
   out_3565707331561062850[1] = 0.0;
   out_3565707331561062850[2] = 0.0;
   out_3565707331561062850[3] = 0.0;
   out_3565707331561062850[4] = 0.0;
   out_3565707331561062850[5] = 0.0;
   out_3565707331561062850[6] = 0.0;
   out_3565707331561062850[7] = 0.0;
   out_3565707331561062850[8] = 0.0;
   out_3565707331561062850[9] = 0.0;
   out_3565707331561062850[10] = 1.0;
   out_3565707331561062850[11] = 0.0;
   out_3565707331561062850[12] = 0.0;
   out_3565707331561062850[13] = 0.0;
   out_3565707331561062850[14] = 0.0;
   out_3565707331561062850[15] = 0.0;
   out_3565707331561062850[16] = 0.0;
   out_3565707331561062850[17] = 0.0;
   out_3565707331561062850[18] = 0.0;
   out_3565707331561062850[19] = 0.0;
   out_3565707331561062850[20] = 1.0;
   out_3565707331561062850[21] = 0.0;
   out_3565707331561062850[22] = 0.0;
   out_3565707331561062850[23] = 0.0;
   out_3565707331561062850[24] = 0.0;
   out_3565707331561062850[25] = 0.0;
   out_3565707331561062850[26] = 0.0;
   out_3565707331561062850[27] = 0.0;
   out_3565707331561062850[28] = 0.0;
   out_3565707331561062850[29] = 0.0;
   out_3565707331561062850[30] = 1.0;
   out_3565707331561062850[31] = 0.0;
   out_3565707331561062850[32] = 0.0;
   out_3565707331561062850[33] = 0.0;
   out_3565707331561062850[34] = 0.0;
   out_3565707331561062850[35] = 0.0;
   out_3565707331561062850[36] = 0.0;
   out_3565707331561062850[37] = 0.0;
   out_3565707331561062850[38] = 0.0;
   out_3565707331561062850[39] = 0.0;
   out_3565707331561062850[40] = 1.0;
   out_3565707331561062850[41] = 0.0;
   out_3565707331561062850[42] = 0.0;
   out_3565707331561062850[43] = 0.0;
   out_3565707331561062850[44] = 0.0;
   out_3565707331561062850[45] = 0.0;
   out_3565707331561062850[46] = 0.0;
   out_3565707331561062850[47] = 0.0;
   out_3565707331561062850[48] = 0.0;
   out_3565707331561062850[49] = 0.0;
   out_3565707331561062850[50] = 1.0;
   out_3565707331561062850[51] = 0.0;
   out_3565707331561062850[52] = 0.0;
   out_3565707331561062850[53] = 0.0;
   out_3565707331561062850[54] = 0.0;
   out_3565707331561062850[55] = 0.0;
   out_3565707331561062850[56] = 0.0;
   out_3565707331561062850[57] = 0.0;
   out_3565707331561062850[58] = 0.0;
   out_3565707331561062850[59] = 0.0;
   out_3565707331561062850[60] = 1.0;
   out_3565707331561062850[61] = 0.0;
   out_3565707331561062850[62] = 0.0;
   out_3565707331561062850[63] = 0.0;
   out_3565707331561062850[64] = 0.0;
   out_3565707331561062850[65] = 0.0;
   out_3565707331561062850[66] = 0.0;
   out_3565707331561062850[67] = 0.0;
   out_3565707331561062850[68] = 0.0;
   out_3565707331561062850[69] = 0.0;
   out_3565707331561062850[70] = 1.0;
   out_3565707331561062850[71] = 0.0;
   out_3565707331561062850[72] = 0.0;
   out_3565707331561062850[73] = 0.0;
   out_3565707331561062850[74] = 0.0;
   out_3565707331561062850[75] = 0.0;
   out_3565707331561062850[76] = 0.0;
   out_3565707331561062850[77] = 0.0;
   out_3565707331561062850[78] = 0.0;
   out_3565707331561062850[79] = 0.0;
   out_3565707331561062850[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4540715256109626486) {
   out_4540715256109626486[0] = state[0];
   out_4540715256109626486[1] = state[1];
   out_4540715256109626486[2] = state[2];
   out_4540715256109626486[3] = state[3];
   out_4540715256109626486[4] = state[4];
   out_4540715256109626486[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_4540715256109626486[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4540715256109626486[7] = state[7];
   out_4540715256109626486[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7967237094057246467) {
   out_7967237094057246467[0] = 1;
   out_7967237094057246467[1] = 0;
   out_7967237094057246467[2] = 0;
   out_7967237094057246467[3] = 0;
   out_7967237094057246467[4] = 0;
   out_7967237094057246467[5] = 0;
   out_7967237094057246467[6] = 0;
   out_7967237094057246467[7] = 0;
   out_7967237094057246467[8] = 0;
   out_7967237094057246467[9] = 0;
   out_7967237094057246467[10] = 1;
   out_7967237094057246467[11] = 0;
   out_7967237094057246467[12] = 0;
   out_7967237094057246467[13] = 0;
   out_7967237094057246467[14] = 0;
   out_7967237094057246467[15] = 0;
   out_7967237094057246467[16] = 0;
   out_7967237094057246467[17] = 0;
   out_7967237094057246467[18] = 0;
   out_7967237094057246467[19] = 0;
   out_7967237094057246467[20] = 1;
   out_7967237094057246467[21] = 0;
   out_7967237094057246467[22] = 0;
   out_7967237094057246467[23] = 0;
   out_7967237094057246467[24] = 0;
   out_7967237094057246467[25] = 0;
   out_7967237094057246467[26] = 0;
   out_7967237094057246467[27] = 0;
   out_7967237094057246467[28] = 0;
   out_7967237094057246467[29] = 0;
   out_7967237094057246467[30] = 1;
   out_7967237094057246467[31] = 0;
   out_7967237094057246467[32] = 0;
   out_7967237094057246467[33] = 0;
   out_7967237094057246467[34] = 0;
   out_7967237094057246467[35] = 0;
   out_7967237094057246467[36] = 0;
   out_7967237094057246467[37] = 0;
   out_7967237094057246467[38] = 0;
   out_7967237094057246467[39] = 0;
   out_7967237094057246467[40] = 1;
   out_7967237094057246467[41] = 0;
   out_7967237094057246467[42] = 0;
   out_7967237094057246467[43] = 0;
   out_7967237094057246467[44] = 0;
   out_7967237094057246467[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_7967237094057246467[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_7967237094057246467[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_7967237094057246467[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_7967237094057246467[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_7967237094057246467[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_7967237094057246467[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_7967237094057246467[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_7967237094057246467[53] = -9.8100000000000005*dt;
   out_7967237094057246467[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7967237094057246467[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7967237094057246467[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7967237094057246467[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7967237094057246467[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7967237094057246467[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7967237094057246467[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7967237094057246467[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7967237094057246467[62] = 0;
   out_7967237094057246467[63] = 0;
   out_7967237094057246467[64] = 0;
   out_7967237094057246467[65] = 0;
   out_7967237094057246467[66] = 0;
   out_7967237094057246467[67] = 0;
   out_7967237094057246467[68] = 0;
   out_7967237094057246467[69] = 0;
   out_7967237094057246467[70] = 1;
   out_7967237094057246467[71] = 0;
   out_7967237094057246467[72] = 0;
   out_7967237094057246467[73] = 0;
   out_7967237094057246467[74] = 0;
   out_7967237094057246467[75] = 0;
   out_7967237094057246467[76] = 0;
   out_7967237094057246467[77] = 0;
   out_7967237094057246467[78] = 0;
   out_7967237094057246467[79] = 0;
   out_7967237094057246467[80] = 1;
}
void h_25(double *state, double *unused, double *out_7920998191948997625) {
   out_7920998191948997625[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7088687981550554527) {
   out_7088687981550554527[0] = 0;
   out_7088687981550554527[1] = 0;
   out_7088687981550554527[2] = 0;
   out_7088687981550554527[3] = 0;
   out_7088687981550554527[4] = 0;
   out_7088687981550554527[5] = 0;
   out_7088687981550554527[6] = 1;
   out_7088687981550554527[7] = 0;
   out_7088687981550554527[8] = 0;
}
void h_24(double *state, double *unused, double *out_6196639876122843478) {
   out_6196639876122843478[0] = state[4];
   out_6196639876122843478[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4703850634050811332) {
   out_4703850634050811332[0] = 0;
   out_4703850634050811332[1] = 0;
   out_4703850634050811332[2] = 0;
   out_4703850634050811332[3] = 0;
   out_4703850634050811332[4] = 1;
   out_4703850634050811332[5] = 0;
   out_4703850634050811332[6] = 0;
   out_4703850634050811332[7] = 0;
   out_4703850634050811332[8] = 0;
   out_4703850634050811332[9] = 0;
   out_4703850634050811332[10] = 0;
   out_4703850634050811332[11] = 0;
   out_4703850634050811332[12] = 0;
   out_4703850634050811332[13] = 0;
   out_4703850634050811332[14] = 1;
   out_4703850634050811332[15] = 0;
   out_4703850634050811332[16] = 0;
   out_4703850634050811332[17] = 0;
}
void h_30(double *state, double *unused, double *out_39725541194948440) {
   out_39725541194948440[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6959349034407314457) {
   out_6959349034407314457[0] = 0;
   out_6959349034407314457[1] = 0;
   out_6959349034407314457[2] = 0;
   out_6959349034407314457[3] = 0;
   out_6959349034407314457[4] = 1;
   out_6959349034407314457[5] = 0;
   out_6959349034407314457[6] = 0;
   out_6959349034407314457[7] = 0;
   out_6959349034407314457[8] = 0;
}
void h_26(double *state, double *unused, double *out_4922654456486344792) {
   out_4922654456486344792[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3347184662676498303) {
   out_3347184662676498303[0] = 0;
   out_3347184662676498303[1] = 0;
   out_3347184662676498303[2] = 0;
   out_3347184662676498303[3] = 0;
   out_3347184662676498303[4] = 0;
   out_3347184662676498303[5] = 0;
   out_3347184662676498303[6] = 0;
   out_3347184662676498303[7] = 1;
   out_3347184662676498303[8] = 0;
}
void h_27(double *state, double *unused, double *out_7093448359098040806) {
   out_7093448359098040806[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4784585722606889546) {
   out_4784585722606889546[0] = 0;
   out_4784585722606889546[1] = 0;
   out_4784585722606889546[2] = 0;
   out_4784585722606889546[3] = 1;
   out_4784585722606889546[4] = 0;
   out_4784585722606889546[5] = 0;
   out_4784585722606889546[6] = 0;
   out_4784585722606889546[7] = 0;
   out_4784585722606889546[8] = 0;
}
void h_29(double *state, double *unused, double *out_2644130862003646091) {
   out_2644130862003646091[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3071222995737338513) {
   out_3071222995737338513[0] = 0;
   out_3071222995737338513[1] = 1;
   out_3071222995737338513[2] = 0;
   out_3071222995737338513[3] = 0;
   out_3071222995737338513[4] = 0;
   out_3071222995737338513[5] = 0;
   out_3071222995737338513[6] = 0;
   out_3071222995737338513[7] = 0;
   out_3071222995737338513[8] = 0;
}
void h_28(double *state, double *unused, double *out_2091775091437195161) {
   out_2091775091437195161[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2011176021332192061) {
   out_2011176021332192061[0] = 1;
   out_2011176021332192061[1] = 0;
   out_2011176021332192061[2] = 0;
   out_2011176021332192061[3] = 0;
   out_2011176021332192061[4] = 0;
   out_2011176021332192061[5] = 0;
   out_2011176021332192061[6] = 0;
   out_2011176021332192061[7] = 0;
   out_2011176021332192061[8] = 0;
}
void h_31(double *state, double *unused, double *out_6888296353506531641) {
   out_6888296353506531641[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7119333943427514955) {
   out_7119333943427514955[0] = 0;
   out_7119333943427514955[1] = 0;
   out_7119333943427514955[2] = 0;
   out_7119333943427514955[3] = 0;
   out_7119333943427514955[4] = 0;
   out_7119333943427514955[5] = 0;
   out_7119333943427514955[6] = 0;
   out_7119333943427514955[7] = 0;
   out_7119333943427514955[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_797424071113962391) {
  err_fun(nom_x, delta_x, out_797424071113962391);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3075761681704585398) {
  inv_err_fun(nom_x, true_x, out_3075761681704585398);
}
void car_H_mod_fun(double *state, double *out_3565707331561062850) {
  H_mod_fun(state, out_3565707331561062850);
}
void car_f_fun(double *state, double dt, double *out_4540715256109626486) {
  f_fun(state,  dt, out_4540715256109626486);
}
void car_F_fun(double *state, double dt, double *out_7967237094057246467) {
  F_fun(state,  dt, out_7967237094057246467);
}
void car_h_25(double *state, double *unused, double *out_7920998191948997625) {
  h_25(state, unused, out_7920998191948997625);
}
void car_H_25(double *state, double *unused, double *out_7088687981550554527) {
  H_25(state, unused, out_7088687981550554527);
}
void car_h_24(double *state, double *unused, double *out_6196639876122843478) {
  h_24(state, unused, out_6196639876122843478);
}
void car_H_24(double *state, double *unused, double *out_4703850634050811332) {
  H_24(state, unused, out_4703850634050811332);
}
void car_h_30(double *state, double *unused, double *out_39725541194948440) {
  h_30(state, unused, out_39725541194948440);
}
void car_H_30(double *state, double *unused, double *out_6959349034407314457) {
  H_30(state, unused, out_6959349034407314457);
}
void car_h_26(double *state, double *unused, double *out_4922654456486344792) {
  h_26(state, unused, out_4922654456486344792);
}
void car_H_26(double *state, double *unused, double *out_3347184662676498303) {
  H_26(state, unused, out_3347184662676498303);
}
void car_h_27(double *state, double *unused, double *out_7093448359098040806) {
  h_27(state, unused, out_7093448359098040806);
}
void car_H_27(double *state, double *unused, double *out_4784585722606889546) {
  H_27(state, unused, out_4784585722606889546);
}
void car_h_29(double *state, double *unused, double *out_2644130862003646091) {
  h_29(state, unused, out_2644130862003646091);
}
void car_H_29(double *state, double *unused, double *out_3071222995737338513) {
  H_29(state, unused, out_3071222995737338513);
}
void car_h_28(double *state, double *unused, double *out_2091775091437195161) {
  h_28(state, unused, out_2091775091437195161);
}
void car_H_28(double *state, double *unused, double *out_2011176021332192061) {
  H_28(state, unused, out_2011176021332192061);
}
void car_h_31(double *state, double *unused, double *out_6888296353506531641) {
  h_31(state, unused, out_6888296353506531641);
}
void car_H_31(double *state, double *unused, double *out_7119333943427514955) {
  H_31(state, unused, out_7119333943427514955);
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
