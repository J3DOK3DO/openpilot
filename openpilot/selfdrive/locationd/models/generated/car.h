#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_797424071113962391);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3075761681704585398);
void car_H_mod_fun(double *state, double *out_3565707331561062850);
void car_f_fun(double *state, double dt, double *out_4540715256109626486);
void car_F_fun(double *state, double dt, double *out_7967237094057246467);
void car_h_25(double *state, double *unused, double *out_7920998191948997625);
void car_H_25(double *state, double *unused, double *out_7088687981550554527);
void car_h_24(double *state, double *unused, double *out_6196639876122843478);
void car_H_24(double *state, double *unused, double *out_4703850634050811332);
void car_h_30(double *state, double *unused, double *out_39725541194948440);
void car_H_30(double *state, double *unused, double *out_6959349034407314457);
void car_h_26(double *state, double *unused, double *out_4922654456486344792);
void car_H_26(double *state, double *unused, double *out_3347184662676498303);
void car_h_27(double *state, double *unused, double *out_7093448359098040806);
void car_H_27(double *state, double *unused, double *out_4784585722606889546);
void car_h_29(double *state, double *unused, double *out_2644130862003646091);
void car_H_29(double *state, double *unused, double *out_3071222995737338513);
void car_h_28(double *state, double *unused, double *out_2091775091437195161);
void car_H_28(double *state, double *unused, double *out_2011176021332192061);
void car_h_31(double *state, double *unused, double *out_6888296353506531641);
void car_H_31(double *state, double *unused, double *out_7119333943427514955);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}