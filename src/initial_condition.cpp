#ifndef INITIAL_CONDITION_CPP
#define INITIAL_CONDITION_CPP

#include "simulation.hpp"

Scalar initial_condition(int& var, Scalar& x){
  Scalar ci;

  Scalar eta    = 0.1 * exp(-x*x); // free surface elevation
  Scalar u      = 0.0; // velocity
  Scalar b      = -1.0; // bathymetry
  Scalar h      = eta - b; 

  switch ( var ) {
      case 0: // h
        ci = h;
        break;
      case 1: // q
        ci = h*u;
        break;
      case nVar:// H
        ci = -b;
        break;
      default:
        ci = 0;
        break;
  }

  return ci;
}


Scalar *read_initial_condition(Simulation& data, Scalar *x) {

  Scalar* U  = new Scalar[data.nCells * (nVar + nPar)]();

    for (int i=0; i < data.nCells; i++) {
        for (int var=0; var < (nVar+nPar); var++) {

            U[idx(i, var)] = initial_condition(var, x[i]);
        }
    }

    return U;
}

#endif
