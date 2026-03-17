#ifndef _SIMULATION_CPP
#define _SIMULATION_CPP

#include "simulation.hpp"

Scalar *set_domain(Simulation& data) {

    if (data.x_max - data.x_min > 0.0) {

        data.dx = (data.x_max - data.x_min) / Scalar(data.nCells);

        Scalar* x  = new Scalar[data.nCells]();
        
        x[0] = data.x_min + 0.5 * data.dx;
    
        for(int i=1; i<data.nCells; i++) {
            
            x[i] = x[i-1] + data.dx;
        }
    
    
        return x;
    }
    else {
        data.dx = 0.0;
        return nullptr;
    }
}

#endif
