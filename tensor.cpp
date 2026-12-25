#include <iostream>
#include <vector>
#include <stdexcept>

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
        Tensor trasposed(rows, cols);
        for(int i = 0; i< rows; i++){
            for(int j = 0; j< cols; j++){
                trasposed.data[j*cols + i] = data[i*cols + j];
            }
        }
        return trasposed;
    }
    Tensor operator*(const Tensor& scnd_data) const{
        if(cols != scnd_data.rows){
            throw std::invalid_argument("Sizes are diffrent on multiplication");
        }Tensor result(rows, scnd_data.cols);
            for(int i = 0; i<rows; i++){
               for(int j = 0; j<scnd_data.cols; j++){
                    double soma = 0;
                    for(int k = 0; k<cols; k++){
                        soma += data[i*cols + k] * scnd_data.data[i*scnd_data.cols +  j];
                    }
                    result.data[i * scnd_data.cols + j] = soma;
                }
        } 
        return result;      
    }
};
int main(){
    std::cout << "Matriz" << "\n";
    Tensor t(3, 3, {1, 2, 3, 4, 5, 6, 7, 8, 9});
    t.printMatrix();
    std::cout << "Transposta" << "\n";
    Tensor t_transposta = t.transpose();
    t_transposta.printMatrix();
    std::cout << "Multiplicadas" << "\n";
    Tensor multiplicada = t*t_transposta;
    multiplicada.printMatrix();
    return 0;
}
