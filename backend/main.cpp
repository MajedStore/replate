#include "libraries/httplib.h"
#include "libraries/json.hpp"

#include "Models.cpp"
#include "LinkedList.cpp"
#include "Queue.cpp"
#include "PriorityQueue.cpp"
#include "Stack.cpp"
#include "Graph.cpp"
#include "FoodMatching.cpp"
#include "FileManager.cpp"
#include "WebServer.cpp"

int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--demo-data") {
        return generateDemoData();
    }
    int port = 8080;
    if (argc > 1) {
        port = atoi(argv[1]);
    }
    return runWebServer(port);
}
