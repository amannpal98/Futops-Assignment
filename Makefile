all:
	g++ -std=c++11 -pthread src/*.cpp -Iinclude -o realtime_logger

