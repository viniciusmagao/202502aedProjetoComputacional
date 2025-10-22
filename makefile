#all: lista1
#g++ -std=c++11 -Wall 202502_aedLista1.cpp -o programa

# NOME DO EXECUTAVEL
TARGET = proj

# compilador
CXX = g++

# flags de compilacao
CXXFLAGS = -Wall -g

# arquivos fonte
SRCS = projComputacional_v1.cpp

# arquivos gerados a partir dos fontes
OBJS = $(SRCS:.cpp=.o)

# regra padrao
all: $(TARGET)

# para construir o executavel
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# como compilar os arquivos .cpp em .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# limpa arquivos gerados
clean:
	rm -f $(TARGET) $(OBJS)