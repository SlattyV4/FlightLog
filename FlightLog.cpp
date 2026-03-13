#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>

using namespace std;

struct PathInfo {
    vector<string> path;
    int numFlights;
};

class Graph {
private:
    unordered_map<string, vector<string>> adjacencyList;
    unordered_map<string, bool> visited;

public:
    void createAdjacencyList(const string filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Unable to open file" << endl;
            return;
        }
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string airline, airlineID, src, sourceID, dest, destID, codeshare, stops, equipment;
            
            getline(ss, airline, ',');
            getline(ss, airlineID, ',');
            getline(ss, src, ',');
            getline(ss, sourceID, ',');
            getline(ss, dest, ',');
            getline(ss, destID, ',');
            getline(ss, codeshare, ',');
            getline(ss, stops, ',');
            getline(ss, equipment, ',');
            
            adjacencyList[src].push_back(dest);
            adjacencyList[dest]; // Ensure the destination airport is in the adjacency list even if it has no outgoing flights
        }
        file.close();
    }

    bool isWeaklyConnected() {
        if (adjacencyList.empty()) return false;
        
        queue<string> q;
        visited.clear();
        
        for (const auto &pair : adjacencyList) {
            visited[pair.first] = false;
        }
        
        auto start = adjacencyList.begin()->first;
        q.push(start);
        visited[start] = true;
        int count = 1;
        
        while (!q.empty()) {
            string city = q.front();
            q.pop();
            
            for (const auto &adj : adjacencyList[city]) {
                if (!visited[adj]) {
                    visited[adj] = true;
                    q.push(adj);
                    count++;
                }
            }
        }
        return count == adjacencyList.size();
    }

    PathInfo findMinFlights(const string &start, const string &end) {
        PathInfo result;
        result.numFlights = -1;
        
        if (adjacencyList.find(start) == adjacencyList.end() || adjacencyList.find(end) == adjacencyList.end()) {
            return result;
        }
        
        queue<PathInfo> q;
        visited.clear();
        
        for (const auto &pair : adjacencyList) {
            visited[pair.first] = false;
        }
        
        q.push({{start}, 0});
        visited[start] = true;
        
        while (!q.empty()) {
            auto current = q.front();
            q.pop();
            
            string city = current.path.back();
            if (city == end) {
                return current;
            }
            
            for (const auto &adj : adjacencyList[city]) {
                if (!visited[adj]) {
                    visited[adj] = true;
                    PathInfo newPath = current;
                    newPath.path.push_back(adj);
                    newPath.numFlights++;
                    q.push(newPath);
                }
            }
        }
        return result;
    }

    bool isValidCity(const string city) {
        return adjacencyList.find(city) != adjacencyList.end();
    }
};

int main() {
    Graph graph;
    string filename = "routes.dat";
    
    graph.createAdjacencyList(filename);
    
    if (graph.isWeaklyConnected()) {
        cout << "The graph is weakly connected." << endl;
    } else {
        cout << "The graph is not weakly connected." << endl;
    }
    
    string startCity, endCity;
    cout << "Enter start city: ";
    cin >> startCity;
    cout << "Enter end city: ";
    cin >> endCity;
    
    if (!graph.isValidCity(startCity)) {
        cout << "Error: Start city " << startCity << " not found in the data." << endl;
        return 1;
    }
    
    if (!graph.isValidCity(endCity)) {
        cout << "Error: End city " << endCity << " not found in the data." << endl;
        return 1;
    }
    
    auto result = graph.findMinFlights(startCity, endCity);
    if (result.numFlights != -1) {
        cout << result.numFlights << " ";
        for (const auto &city : result.path) {
            cout << city << " ";
        }
        cout << endl;
    } else {
        cout << "No path found between " << startCity << " and " << endCity << endl;
    }
    
    return 0;
}