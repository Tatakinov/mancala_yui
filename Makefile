LIBRARY			= yui.dll
CXX					= g++
CXXFLAGS		= -I . -Wall -Ofast -std=c++17
LD					= g++
LDFLAGS			= -shared
OBJS				= saori.o saori_windows.o header.o request.o response.o \
					  mancala.o variant_factory.o variant_kalah.o
ALL					= all

.SUFFIXES: .cc .o

.PHONY: all
all: $(LIBRARY)

$(LIBRARY): $(OBJS)
	$(LD) $(LDFLAGS) -o $(LIBRARY) $(OBJS)

.cc.o:
	$(CXX) $(CXXFLAGS) -c $<

.PHONY: clean
clean:
	rm -f *.o *.exp *.lib *.exe *.dll
