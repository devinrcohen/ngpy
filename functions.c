//
// Created by devinrcohen on 12/16/26.
//

#include "library.h"
#include "utils.h"

float db(vecvalues *vals) {
    return 20*log10(mag(vals->creal, vals->cimag));
}

float mag(double real, double imag) {
    return sqrt(real*real+imag*imag);
}

float phase_deg(vecvalues *vals) {
    return (180.0/M_PI) * atan2(vals->cimag, vals->creal);
}