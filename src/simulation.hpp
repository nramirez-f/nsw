#ifndef _PARAMETERS_HPP
#define _PARAMETERS_HPP

// Standard C++ Library Headers
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <initializer_list>
#include <cfloat>
#include <vector>
#include <cmath>
#include <functional>
#include <chrono>
#include <unordered_map>

// External Libraries
#include <netcdf.h>

// Namespaces
using namespace std;

// Types
typedef double Scalar;

// Constants
#define EPSILON     DBL_EPSILON
#define PI          Scalar(3.14159265358979323)
#define G           Scalar(9.81) // Gravitational acceleration
#define SQRT2       Scalar(1.41421356237309504) // Square root of 2

// Equation
#define nDim        2 // Number of dimensions: t, x
#define nVar        2 // Number of conserved variables: h(0), q=h*u(1)
#define nPar        1 // Number of parameters: H(2)

// Scheme Configuration
#define CFL         0.5 // Courant-Friedrichs-Lewy condition
#define BCS         0 // Type of Boundary Conditions: 0=Periodic, 1=Open

// Indexation
#define idx(i, var) ((i) * (nVar+nPar) + (var))

// Local Riemann States Indexing
#if BCS == 0
    #define iL(i) (((i) > 0) ? ((i) - 1) : ((data.nCells) - 1))
    #define iR(i) (((i) < (data.nCells)) ? (i) : 0)
#elif BCS == 1
    #define iL(i) ((i) - (1 * ((i) > 0)))
    #define iR(i) ((i) - (1 * ((i) == data.nCells)))
#endif

// Volumes Indexing
# if BCS == 0
    #define iV(i,s) ((((i) + (s)) % (data.nCells) + (data.nCells)) % (data.nCells))
#elif BCS == 1
    #define iV(i, s) ((i) + (s) < 0 ? 0 : ((i) + (s) > (data.nCells) - 1 ? (data.nCells) - 1 : (i) + (s)))
#endif


struct Simulation {

    int nCells = 0; // Number of cells
    int iteration = 0; // Current iteration number
    int itSaved = 0; // Number of iterations saved

    Scalar x_min, x_max;
    Scalar dx;

    Scalar t = 0.0;
    Scalar dt = 0.0;
    Scalar T = 0.0;
    Scalar tSave = 0.0;
    Scalar dtSave = 0.0;
    
    char filename[50] = {};
};

// NetCDF Configuration
namespace NetCDFDims {
    const char* X_NAME = "x";
    const char* X_DESC = "x axis";
    const char* TIME_NAME = "time";
    const char* TIME_DESC = "dataulation time";
}

#define nVarNetCDF 3
const std::vector<std::string> nameVarNetCDF = {
    "h", "q", "H",
};

inline Scalar variable_netcdf(int var, int i, const Scalar* U) {
    switch(var) {
        case 0: // water height
            return U[idx(i, 0)];
        case 1: // discharge
            return U[idx(i, 1)];        
        case 2: { // Bathymetry
            return -U[idx(i, nVar)];
        }
        default:
            return 0.0;
    }
}

#endif