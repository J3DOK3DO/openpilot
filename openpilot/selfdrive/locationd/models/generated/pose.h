#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_597276929745536326);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8238155437060776193);
void pose_H_mod_fun(double *state, double *out_3690947434193556726);
void pose_f_fun(double *state, double dt, double *out_7679153992040332535);
void pose_F_fun(double *state, double dt, double *out_6876896797008317783);
void pose_h_4(double *state, double *unused, double *out_6911347857562458938);
void pose_H_4(double *state, double *unused, double *out_8907714832764036169);
void pose_h_10(double *state, double *unused, double *out_3735970412487598360);
void pose_H_10(double *state, double *unused, double *out_3000524419632414502);
void pose_h_13(double *state, double *unused, double *out_8716298189875095141);
void pose_H_13(double *state, double *unused, double *out_6326755415613182646);
void pose_h_14(double *state, double *unused, double *out_5820821620726347277);
void pose_H_14(double *state, double *unused, double *out_5575788384606030918);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}