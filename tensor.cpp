#include <iostream>
#include <vector>
#include <stdexcept>
#include <random>

void printMatrix(int rows, int cols, std::vector<double> data);
class Tensor
{
private:
    int id;
    int rows;
    int cols;
    std::vector<double> data;

public:
    Tensor(int rows, int cols, const std::vector<double> &data) : id(2), rows(rows), cols(cols), data(data)
    {
        if (data.size() != rows * cols)
        {
            throw std::invalid_argument("Sizes are different");
        }
    }
    Tensor(int rows, int cols) : id(1), rows(rows), cols(cols), data(rows * cols, 0.0) {}

    void printMatrix()const{
        for (int i = 0; i < data.size(); i++)
        {
            std::cout << data[i] << " ";
            if ((i + 1) % cols == 0)
            {
                std::cout << "\n";
            }
        }
    }
    Tensor transpose()const{
        Tensor trasposed(cols,rows);
        for(int i = 0; i< rows; i++){
            for(int j = 0; j< cols; j++){
                trasposed.data[j*rows + i] = data[i*cols + j];
            }
        }
        return trasposed;
    }
    Tensor operator*(const Tensor& scnd_data) const{
        if(cols != scnd_data.rows){
            throw std::invalid_argument("Sizes are differnt on multiplication");
        }Tensor result(rows, scnd_data.cols);
            for(int i = 0; i<rows; i++){
               for(int j = 0; j<scnd_data.cols; j++){
                    double soma = 0;
                    for(int k = 0; k<cols; k++){
                        soma += data[i*cols + k] * scnd_data.data[k*scnd_data.cols +  j];
                    }
                    result.data[i * scnd_data.cols + j] = soma;
                }
        } 
        return result;      
    }
    Tensor operator-(const Tensor& scnd_data) const{
        if(cols != scnd_data.cols || rows != scnd_data.rows){
            throw std::invalid_argument("Sizes are different on subtraction");
        }
        Tensor result(rows, cols);
        for(int i = 0; i<data.size(); i++){
            result.data[i] = data[i] - scnd_data.data[i];
        }
        return result;
    }
    Tensor operator*(double scalar) const{
        Tensor result(rows, cols);
        for(int i =0; i<data.size(); i++){
            result.data[i] = data[i]*scalar;
        } 
        return(result);
    }
    Tensor multElementByElement(const Tensor& scnd_data)const{
        if(cols != scnd_data.cols || rows != scnd_data.rows){
            throw std::invalid_argument("Sizes are different on multiplication element by element");
        }
        Tensor result(rows, cols);
        for(int i = 0; i<data.size(); i++){
            result.data[i] = data[i] * scnd_data.data[i];
        }
        return result;
    }
    Tensor nonLinearization() const{
        //RELU
        Tensor result(rows, cols);
        for(int i = 0; i<data.size(); i++){
            if(data[i]<0){
                result.data[i]=0.0;
            }else{
                result.data[i]=data[i];
            }
        }
        return result;
    }
    Tensor randomMatrix()const{
        double limit = std::sqrt(6.0 / rows);
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> dist(-limit, limit);
        Tensor random(rows, cols);
        for(int i = 0; i<data.size(); i++){
            random.data[i] = dist(gen);
        }
        return random;
    }
    Tensor sumColumns()const{
        Tensor columnsSummed(1,cols);
        for(int i = 0; i<rows; i++){
            for(int j = 0; j<cols; j++){
                columnsSummed.data[j]+=data[i*cols + j];
            }
        }
        return columnsSummed;
    }
    Tensor addBias(const Tensor& bias)const{
         if (bias.rows != 1 || bias.cols != cols) {
            throw std::invalid_argument("Bias must be 1 x cols");
        }
        Tensor sumBias(rows,cols);
        for(int i = 0; i<rows; i++){
            for (int j =0; j<cols;j++){
                sumBias.data[i*cols + j]=data[i*cols + j] + bias.data[j];
            }
        }
        return sumBias;
    }
    // Can change based on nonlinear function
    Tensor relu_deriv() const {
        Tensor result(rows, cols);
        for (int i = 0; i < data.size(); i++) {
            if(data[i]>0.0){
                result.data[i] = 1.0;
            }else{
                result.data[i]=0.0;
            }
        }
        return result;
    }

    int getRows(){
        return rows;
    }
    int getColumns(){
        return cols;
    }
};
