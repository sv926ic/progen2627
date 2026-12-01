/*#include <iostream>

// argc is the number of command line arguments
// argv is an array of C-style strings
// we'll see what this means more in detail later on

int main(int argc, char* argv[]){

    for(int i = 0; i < argc; i++){
        std::cout << argv[i] << std::endl;
    }

}*/

/*#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>

int main(int argc, char* argv[]){
    std::ifstream filearg1;
    std::string argfile1;
    argfile1 = argv[1];
    filearg1.open(argfile1);
    std::vector<std::string> vf1;
    if(!filearg1.is_open()){
        std::cout << "Error opening file" << std::endl;
        return EXIT_FAILURE;
    }
    std::string tmp;
    while(filearg1 >> tmp){
        vf1.push_back(tmp);
    }
    filearg1.close();

    for(int i = 0; i < vf1.size(); i++){
        std::cout << vf1[i] << std::endl;
    }


}*/

/*#include <iostream>
#include <vector>
#include <string>
#include <fstream>

// useful for manipulation of strings
#include <sstream>

// to set precision when printing
#include <iomanip>

std::vector<double> line_to_vector(std::string s){

    std::stringstream ss;
    std::string tmp;
    std::vector<double> out;

    // we can use a stringstream as if it were a stream object 
    // such as std::cout or something of type
    // std::ifstream or std::ofstream

    ss << s;
    while(ss >> tmp){
        // std::stod converts from string to double
        out.push_back(std::stod(tmp));
    }
    return out;
}

std::vector<std::vector<double>> read_matrix_from_file(std::string input_file){

    std::ifstream infile;
    infile.open(input_file);
    if(!infile.is_open()){
        std::cout << "error opening file " << input_file << std::endl;
        std::exit(EXIT_FAILURE);
    }

    std::string line;
    std::vector<std::vector<double>> out;

    // std::getline reads a whole line as a string
    // by default the separator is the newline
    // rather than any whitespace
    while(std::getline(infile, line)){
        out.push_back(line_to_vector(line));
    }

    return out;
}

// sum of two matrices
std::vector<std::vector<double>> 
matrix_sum
(
    const std::vector<std::vector<double>>& m1,
    const std::vector<std::vector<double>>& m2
)
{ 

    std::vector<std::vector<double>> out;

    for(int i = 0; i < m1.size(); i++){

        std::vector<double> row;
        for(int j = 0; j < m1[0].size(); j++){

            // bidimensional indexing
            row.push_back(m1[i][j] + m2[i][j]);
        }
        out.push_back(row);

    }

    return out;

}

std::string matrix_to_string(std::vector<std::vector<double>> m){

    std::stringstream out;
    // to set precision when printing
    out << std::fixed << std::setprecision(2);

    for(int i = 0; i < m.size(); i++){
        for(int j = 0; j < m[0].size(); j++){
            out << (m[i][j]) << "\t";
        }
        out << "\n";
    }

    // getting the std::string representation 
    // of this std::stringstream object
    return out.str();
}

int main(int argc, char* argv[]){

    if(argc != 3){
        std::cout << "two arguments needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<std::vector<double>> m1 = read_matrix_from_file(argv[1]);
    std::vector<std::vector<double>> m2 = read_matrix_from_file(argv[2]);

    std::vector<std::vector<double>> m3 = matrix_sum(m1, m2);

    std::cout << matrix_to_string(m1) << std::endl;
    std::cout << "+" << std::endl << std::endl;
    std::cout << matrix_to_string(m2) << std::endl;
    std::cout << "=" << std::endl << std::endl;
    std::cout << matrix_to_string(m3) << std::endl;

}*/

/*#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>

std::vector<double> line_to_vector(std::string s){

    std::stringstream ss;
    std::string tmp;
    std::vector<double> out;

    // we can use a stringstream as if it were a stream object 
    // such as std::cout or something of type
    // std::ifstream or std::ofstream

    ss << s;
    while(ss >> tmp){
        // std::stod converts from string to double
        out.push_back(std::stod(tmp));
    }
    return out;
}

std::vector<std::vector<double>> read_matrix_from_file(std::string input_file){

    std::ifstream infile;
    infile.open(input_file);
    if(!infile.is_open()){
        std::cout << "error opening file " << input_file << std::endl;
        std::exit(EXIT_FAILURE);
    }

    std::string line;
    std::vector<std::vector<double>> out;

    // std::getline reads a whole line as a string
    // by default the separator is the newline
    // rather than any whitespace
    while(std::getline(infile, line)){
        out.push_back(line_to_vector(line));
    }

    return out;
}

std::vector<double> column_extractor(const std::vector<std::vector<double>> &vin, const int &column_selected){
    int j = column_selected;
    std::vector<double> colext;
    for(int i = 0; i < vin.size(); i++){
        double tmp = 0;
        tmp = vin[i][j];
        colext.push_back(tmp);
    }
    return colext;
}

double scalar_dot_product(const std::vector<double> &v1, const std::vector<double> &v2){
    double dot_product_total = 0;
    for(int i = 0; i < v1.size(); i++){
        double index_multiplication = 0;
        index_multiplication = v1[i] * v2[i];
        dot_product_total = dot_product_total + index_multiplication;
    }
    return dot_product_total;
}

std::vector<std::vector<double>> matrix_multiplication(const std::vector<std::vector<double>> &m1, const std::vector<std::vector<double>> &m2){
    std::vector<std::vector<double>> mout;
    for(int i = 0; i < m1.size(); i++){
        std::vector<double> row;
        for(int j = 0; j < m2[0].size(); j++){
            std::vector<double> colextracted = column_extractor(m2, j);
            double dot_product = scalar_dot_product(m1[i], colextracted);
            row.push_back(dot_product);
        }
        mout.push_back(row);
    }
    return mout;
}

std::string matrix_to_string(std::vector<std::vector<double>> m){

    std::stringstream out;
    // to set precision when printing
    out << std::fixed << std::setprecision(2);

    for(int i = 0; i < m.size(); i++){
        for(int j = 0; j < m[0].size(); j++){
            out << (m[i][j]) << "\t";
        }
        out << "\n";
    }

    // getting the std::string representation 
    // of this std::stringstream object
    return out.str();
}


int main(int argc, char* argv[]){

    if(argc != 3){
        std::cout << "two arguments needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<std::vector<double>> m1 = read_matrix_from_file(argv[1]);
    std::vector<std::vector<double>> m2 = read_matrix_from_file(argv[2]);
    std::vector<std::vector<double>> multiplication_result = matrix_multiplication(m1, m2);
    std::string multiplication_string_result = matrix_to_string(multiplication_result);
    std::cout << multiplication_string_result << std::endl;
    std::string expected_result = "9.49\t18.65\t\n21.99\t41.93\t\n";

    bool passed = (multiplication_string_result == expected_result);
    std::cout << "Test passed: " << std::boolalpha << passed << std::endl;
}*/
