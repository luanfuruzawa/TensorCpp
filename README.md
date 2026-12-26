Command to compile CPP code and generate an .exe
g++ tensor.cpp -o tensor.exe
Command to execute compiled file
.\tensor.exe
Command to use on the project root to recompile the Tensor on case of changing something
python setup.py build_ext --inplace
