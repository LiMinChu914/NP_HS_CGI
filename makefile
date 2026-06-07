ifdef OS
	ifeq ($(OS),Windows_NT)
		CXXFLAGS = -std=c++14 -Wall -lws2_32 -lwsock32 -lboost_system
		RM = del
	else
		CXXFLAGS = -std=c++14 -Wall -pedantic -pthread -lboost_system
		RM = rm
	endif
else
	CXXFLAGS = -std=c++14 -Wall -pedantic -pthread -lboost_system
	RM = rm
endif

CXX = g++
CXX_INCLUDE_DIRS = /usr/local/include
CXX_INCLUDE_PARAMS = $(addprefix -I , $(CXX_INCLUDE_DIRS))
CXX_LIB_DIRS = /usr/local/lib
CXX_LIB_PARAMS = $(addprefix -L , $(CXX_LIB_DIRS))

OBJ_FILE = np_http_server.o np_console.o
OBJ_FILE_CGI = np_cgi_server.o generate_panel_html.o console_w.o
TARGET_HTTP_SERVER = http_server
MAIN_HTTP_SERVER = http_server.cpp
TARGET_CONSOLE_CGI = console.cgi
MAIN_CONSOLE_CGI = console.cpp
TARGET_CGI_SERVER = cgi_server.exe
MAIN_CGI_SERVER = cgi_server.cpp

.PHONY: part1 part2 debug clean

all: CXXFLAGS += -DNDEBUG
part1: clean debug
part1: $(TARGET_HTTP_SERVER) $(TARGET_CONSOLE_CGI)
part2: clean
part2: $(TARGET_CGI_SERVER)

debug: CXXFLAGS += -DDEBUG -g
debug: $(TARGET_HTTP_SERVER) $(TARGET_CONSOLE_CGI) $(TARGET_CGI_SERVER)

$(TARGET_HTTP_SERVER): $(MAIN_HTTP_SERVER) $(OBJ_FILE)
	$(CXX) -o $@ $^ $(CXX_INCLUDE_PARAMS) $(CXX_LIB_PARAMS) $(CXXFLAGS)

$(TARGET_CONSOLE_CGI): $(MAIN_CONSOLE_CGI) $(OBJ_FILE)
	$(CXX) -o $@ $^ $(CXX_INCLUDE_PARAMS) $(CXX_LIB_PARAMS) $(CXXFLAGS)

$(TARGET_CGI_SERVER): $(MAIN_CGI_SERVER) $(OBJ_FILE_CGI)
	$(CXX) -o $@ $^ $(CXX_INCLUDE_PARAMS) $(CXX_LIB_PARAMS) $(CXXFLAGS)

%.o: npshell_tool/%.cpp
	$(CXX) -c -o $@ $< $(CXX_INCLUDE_PARAMS) $(CXX_LIB_PARAMS) $(CXXFLAGS)


clean:
	-$(RM) $(OBJ_FILE)
	-$(RM) $(OBJ_FILE_CGI)
	-$(RM) $(TARGET_HTTP_SERVER)
	-$(RM) $(TARGET_CONSOLE_CGI)
	-$(RM) $(TARGET_CGI_SERVER)