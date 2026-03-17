#ifndef _INPUT_OUTPUT_CPP
#define _INPUT_OUTPUT_CPP

#include "simulation.hpp"

bool ErrorEnNetCDF;
int ncid_eta;
int time_eta, var_id[nVarNetCDF];

void read_input_data(Simulation& data, const std::string& input_filepath) {

    std::unordered_map<std::string, std::string> values;
    std::string line;
    std::ifstream file(input_filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open the data file: " << input_filepath << std::endl;
        exit(EXIT_FAILURE);
    }

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string value_str;

        if (!(iss >> value_str)) continue;

        size_t pos = line.find('#');
        if (pos == std::string::npos) continue;

        std::string key = line.substr(pos + 1);
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        values[key] = value_str;
    }

    if (values.count("x_min"))      data.x_min     = std::stod(values["x_min"]);
    if (values.count("x_max"))      data.x_max     = std::stod(values["x_max"]);
    if (values.count("nCells"))     data.nCells    = std::stoi(values["nCells"]);
    if (values.count("T"))          data.T         = std::stod(values["T"]);
    if (values.count("dtSave"))     data.dtSave    = std::stod(values["dtSave"]);
    if (values.count("filename")) {
        std::string folder = values["filename"];
        std::strncpy(data.filename, folder.c_str(), sizeof(data.filename) - 1);
        data.filename[sizeof(data.filename) - 1] = '\0';
    }
}

void check_err(int iret)
{
	if ((iret != NC_NOERR) && (! ErrorEnNetCDF)) {
		fprintf(stderr, "%s\n", nc_strerror(iret));
		ErrorEnNetCDF = true;
	}
}

void writevar(int npx, int numt, int var, double* vec) {
    size_t start[nDim] = {static_cast<size_t>(numt), 0};
    size_t count[nDim] = {1, static_cast<size_t>(npx)};
    int iret = nc_put_vara_double(ncid_eta, var_id[var], start, count, vec);
    check_err(iret);
    iret = nc_sync(ncid_eta);
    check_err(iret);
}

void write_tiempo(int numt, double tiempo_act){
    int iret;
	double t_act = tiempo_act;
	const size_t num = numt;
	const size_t uno = 1;

	iret = nc_put_vara_double(ncid_eta, time_eta, &num, &uno, &t_act);
	check_err(iret);
}


void create_output_file(const Simulation& data, Scalar* x) {
    ErrorEnNetCDF = false;

    int ncid;
    int x_dim, time_dim;
    int x_id, time_var_id;
    int var_dims[nDim];
    double fill_double = -1e+30;

    int* p_ncid = &ncid_eta;
    int* time_id = &time_eta;

    int iret = nc_create(data.filename, NC_CLOBBER, p_ncid);
    check_err(iret);
    ncid = *p_ncid;

    iret = nc_def_dim(ncid, NetCDFDims::X_NAME, data.nCells, &x_dim);
    check_err(iret);
    iret = nc_def_dim(ncid, NetCDFDims::TIME_NAME, NC_UNLIMITED, &time_dim);
    check_err(iret);

    iret = nc_def_var(ncid, NetCDFDims::X_NAME, NC_DOUBLE, 1, &x_dim, &x_id);
    check_err(iret);
    iret = nc_put_att_text(ncid, x_id, "Description", strlen(NetCDFDims::X_DESC), NetCDFDims::X_DESC);
    check_err(iret);

    iret = nc_def_var(ncid, NetCDFDims::TIME_NAME, NC_DOUBLE, 1, &time_dim, &time_var_id);
    check_err(iret);
    *time_id = time_var_id;
    iret = nc_put_att_text(ncid, time_var_id, "Description", strlen(NetCDFDims::TIME_DESC), NetCDFDims::TIME_DESC);
    check_err(iret);

    var_dims[0] = time_dim;
    var_dims[1] = x_dim;

    for (int var=0; var < nVarNetCDF; var++) {
        std::string varname = nameVarNetCDF.at(var);

        iret = nc_def_var(ncid, varname.c_str(), NC_DOUBLE, 2, var_dims, &var_id[var]);
        check_err(iret);

        iret = nc_put_att_double(ncid, var_id[var], "missing_value", NC_DOUBLE, 1, &fill_double);
        check_err(iret);
        iret = nc_put_att_double(ncid, var_id[var], "_FillValue", NC_DOUBLE, 1, &fill_double);
        check_err(iret);
    }

    double val_double = data.T;
    iret = nc_put_att_double(ncid, NC_GLOBAL, "total_simulation_time", NC_DOUBLE, 1, &val_double);
    check_err(iret);

    iret = nc_enddef(ncid);
    check_err(iret);

    iret = nc_put_var_double(ncid, x_id, x);
    check_err(iret);
}

void write_solution(Simulation& data, Scalar* U)
{
    std::vector<Scalar> vec(data.nCells);

    write_tiempo(data.itSaved, data.t);
    for (int var=0; var < nVarNetCDF; ++var) {
        for (int i=0; i < data.nCells; i++) {
            vec[i] = variable_netcdf(var, i, U);
        }
        writevar(data.nCells, data.itSaved, var, vec.data());
    }

    data.itSaved++;
    data.tSave += data.dtSave;
}

void closeNC()
{
    int iret;
    iret = nc_close(ncid_eta);
    check_err(iret);
}

void show_info(const Simulation& data, bool saved = false) {
    
    std::cout << "Iteration " << std::setw(5) << data.iteration
              << " | dt = " << std::scientific << std::setprecision(5) << data.dt
              << " | t = "  << std::scientific << std::setprecision(5) << data.t;

    if (saved)
        std::cout << " [saved]";

    std::cout << std::endl;
}

bool check_and_save(Simulation& data, Scalar* U) {

    if (data.t == data.tSave || data.t == data.T) {
        write_solution(data, U);
        return true;
    }

    return false;
}

#endif
