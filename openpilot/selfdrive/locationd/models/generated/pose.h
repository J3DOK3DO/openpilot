#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4765281528706917766);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4205603010112746157);
void pose_H_mod_fun(double *state, double *out_6862833981966583192);
void pose_f_fun(double *state, double dt, double *out_4045355497214314262);
void pose_F_fun(double *state, double dt, double *out_1544235331201729400);
void pose_h_4(double *state, double *unused, double *out_7422220333621999821);
void pose_H_4(double *state, double *unused, double *out_3588611903175633939);
void pose_h_10(double *state, double *unused, double *out_3257093355086562935);
void pose_H_10(double *state, double *unused, double *out_6247508809991906676);
void pose_h_13(double *state, double *unused, double *out_980619810861774141);
void pose_H_13(double *state, double *unused, double *out_7247500962217216748);
void pose_h_14(double *state, double *unused, double *out_7622559805008122055);
void pose_H_14(double *state, double *unused, double *out_7551852759515118468);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}