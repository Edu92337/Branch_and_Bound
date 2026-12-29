CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -I.
# Gera os .d, para recompilar quando um header (ou Utils/utils.cpp) mudar
DEPFLAGS = -MMD -MP

TARGET = bnb
OBJDIR = obj

# Utils/utils.cpp fica de fora: ele já é incluído por Src/Solucao.cpp
# algoritmo-hungaro/src/main.cpp também: é a main do outro programa
SRCS = Src/main.cpp \
       Src/Solucao.cpp \
       algoritmo-hungaro/src/Data.cpp \
       algoritmo-hungaro/src/hungarian.cpp
OBJS = $(SRCS:%.cpp=$(OBJDIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(TARGET)

rebuild: clean
	$(MAKE) all

-include $(OBJS:.o=.d)

.PHONY: all clean rebuild
