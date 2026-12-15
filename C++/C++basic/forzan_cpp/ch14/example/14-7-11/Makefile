# Integer/SP 예제용 C++ Makefile: g++-15로 컴파일하고 g++-15로 링크한다 (SMake 생성본을 C++용으로 수정)

CXX = g++-15
CXXFLAGS = -std=c++23 -Wall -Wextra -I.
NAME = main
OBJS = integer.o main.o sp.o

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

.PHONY: clean
clean:
	$(RM) $(NAME) $(OBJS)