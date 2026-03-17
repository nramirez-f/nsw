#include "simulation.hpp"
#include "simulation.cpp"
#include "input_output.cpp"
#include "initial_condition.cpp"

int main(int argc, char* argv[]) {

    if (argc != 2) {
        std::cout   << "Error: bad number of parameters" << std::endl
                    << "Usage:" << std::endl
                    << "      " << argv[0] << " <input_filepath>" << std::endl;
        return 1;
    }
    
    Simulation data;
    read_input_data(data, argv[1]);

    Scalar *x  = set_domain(data);
    Scalar *U  = read_initial_condition(data, x);

    create_output_file(data, x);
    write_solution(data, U);

    delete[] x;
    delete[] U;

    return 0;
}
