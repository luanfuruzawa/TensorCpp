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
};
int main(){
    std::cout << "Matriz" << "\n";
    Tensor t(3, 3, {-2,  4, -1, 0, -5,  3, 6, -3,  2});
    t.printMatrix();
    std::cout << "Transposta" << "\n";
    Tensor t_transposta = t.transpose();
    t_transposta.printMatrix();
    std::cout << "Multiplicadas" << "\n";
    Tensor multiplicada = t*t_transposta;
    multiplicada.printMatrix();
    std::cout << "Subtraidas" << "\n";
    Tensor subtraida = t-t_transposta;
    subtraida.printMatrix();
    std::cout << "Multiplicação por escalar" << "\n";
    double scalar = 3;
    Tensor multiplicada_por_escalar = t*scalar;
    multiplicada_por_escalar.printMatrix();
    std::cout << "Multiplicacao elemento por elemento" << "\n";
    Tensor elementoporElemento = t.multElementByElement(t_transposta);
    elementoporElemento.printMatrix();
    std::cout << "Nao linearizacao" << "\n";
    Tensor naoLinear = t.nonLinearization();
    naoLinear.printMatrix();
    std::cout << "Matriz aleatoria" <<"\n";
    Tensor random = Tensor(3,3).randomMatrix();
    random.printMatrix();
    return 0;
}   
