#include <iostream>
#include <unordered_map>
#include <list>
#include <vector>
#include <queue>
#include <algorithm>
#include <windows.h>
#include <chrono>
#include <thread>

using namespace std;

//////////////////////////////////////////////////////
// UI UTILITIES
//////////////////////////////////////////////////////

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void line() {
    cout << "============================================\n";
}

void loading() {
    cout << "\nCalculating Route";
    for (int i = 0; i < 3; i++) {
        cout << ".";
        cout.flush();
        Sleep(400);
    }
    cout << endl;
}

//////////////////////////////////////////////////////
// LRU CACHE
//////////////////////////////////////////////////////

class LRUCache {
    int capacity;
    list<pair<string, vector<string>>> dll;
    unordered_map<string, list<pair<string, vector<string>>>::iterator> map;

public:
    LRUCache(int cap) { capacity = cap; }

    void put(string key, vector<string> route) {
        if (map.find(key) != map.end()) {
            dll.erase(map[key]);
        }
        else if (dll.size() == capacity) {
            auto last = dll.back();
            map.erase(last.first);
            dll.pop_back();
        }

        dll.push_front({key, route});
        map[key] = dll.begin();
    }

    bool get(string key, vector<string>& route) {
        if (map.find(key) == map.end()) return false;

        auto node = map[key];
        route = node->second;

        dll.erase(node);
        dll.push_front({key, route});
        map[key] = dll.begin();

        return true;
    }

    void display() {
        setColor(11);
        cout << "\nRecent Routes (Cache)\n";
        line();

        for (auto it : dll) {
            cout << it.first << " -> ";
            for (auto city : it.second) cout << city << " ";
            cout << endl;
        }

        setColor(7);
    }
};

//////////////////////////////////////////////////////
// GRAPH
//////////////////////////////////////////////////////

class Graph {
    unordered_map<string, vector<pair<string, int>>> adj;

public:
    void addEdge(string u, string v, int weight) {
        adj[u].push_back({v, weight});
        adj[v].push_back({u, weight});
    }

    vector<string> BFS(string start, string end) {
        unordered_map<string, bool> visited;
        unordered_map<string, string> parent;
        queue<string> q;

        q.push(start);
        visited[start] = true;

        while (!q.empty()) {
            string node = q.front(); q.pop();

            if (node == end) break;

            for (auto nbr : adj[node]) {
                if (!visited[nbr.first]) {
                    visited[nbr.first] = true;
                    parent[nbr.first] = node;
                    q.push(nbr.first);
                }
            }
        }

        vector<string> path;
        string curr = end;

        while (curr != start) {
            path.push_back(curr);
            curr = parent[curr];
        }
        path.push_back(start);

        reverse(path.begin(), path.end());
        return path;
    }

    void DFSUtil(string node, unordered_map<string, bool>& visited) {
        visited[node] = true;
        cout << node << " ";

        for (auto nbr : adj[node]) {
            if (!visited[nbr.first])
                DFSUtil(nbr.first, visited);
        }
    }

    void DFS(string start) {
        unordered_map<string, bool> visited;
        setColor(13);
        cout << "\nDFS Traversal: ";
        DFSUtil(start, visited);
        cout << endl;
        setColor(7);
    }

    int calculateDistance(vector<string>& path) {
        int total = 0;

        for (int i = 0; i < path.size() - 1; i++) {
            string u = path[i];
            string v = path[i + 1];

            for (auto nbr : adj[u]) {
                if (nbr.first == v) {
                    total += nbr.second;
                    break;
                }
            }
        }
        return total;
    }
};

//////////////////////////////////////////////////////
// DASHBOARD UI
//////////////////////////////////////////////////////

void header() {
    setColor(14);
    line();
    cout << "        SMART ROUTE DASHBOARD\n";
    line();
    setColor(7);
}

void menu() {
    cout << "\n";
    setColor(10);
    cout << "[1] Find Route\n";
    cout << "[2] DFS Traversal\n";
    cout << "[3] Show Cache\n";
    cout << "[4] Exit\n";
    setColor(7);
    cout << "Enter Choice: ";
}

void showCities(vector<string>& cities) {
    setColor(11);
    cout << "\nAvailable Cities:\n";
    for (int i = 0; i < cities.size(); i++) {
        cout << "[" << i << "] " << cities[i] << endl;
    }
    setColor(7);
}

void resultBox(vector<string>& path, int dist) {
    setColor(10);
    cout << "\n=========== RESULT ===========\n";

    cout << "Route: ";
    for (auto c : path) cout << c << " -> ";
    cout << "END\n";

    cout << "Distance: " << dist << endl;
    cout << "Fuel Cost: Rs " << dist * 10 << endl;

    cout << "==============================\n";
    setColor(7);
}

//////////////////////////////////////////////////////
// MAIN
//////////////////////////////////////////////////////

int main() {

    Graph g;

    vector<string> cities = {"Delhi", "Mumbai", "Chandigarh", "Jaipur", "Lucknow"};

    g.addEdge("Delhi", "Jaipur", 5);
    g.addEdge("Delhi", "Chandigarh", 4);
    g.addEdge("Jaipur", "Mumbai", 8);
    g.addEdge("Chandigarh", "Lucknow", 6);
    g.addEdge("Lucknow", "Mumbai", 7);

    LRUCache cache(3);

    int choice;

    do {
        system("cls");
        header();
        menu();
        cin >> choice;

        if (choice == 1) {
            int s, e;
            showCities(cities);

            cout << "\nEnter Start Index: ";
            cin >> s;
            cout << "Enter End Index: ";
            cin >> e;

            if (s < 0 || s >= cities.size() || e < 0 || e >= cities.size()) {
                setColor(12);
                cout << "Invalid Input!\n";
                setColor(7);
                system("pause");
                continue;
            }

            string key = cities[s] + "-" + cities[e];
            vector<string> path;

            loading();

            if (!cache.get(key, path)) {
                path = g.BFS(cities[s], cities[e]);
                cache.put(key, path);
            } else {
                setColor(11);
                cout << "\nLoaded from Cache!\n";
                setColor(7);
            }

            int dist = g.calculateDistance(path);
            resultBox(path, dist);

            system("pause");
        }

        else if (choice == 2) {
            g.DFS("Delhi");
            system("pause");
        }

        else if (choice == 3) {
            cache.display();
            system("pause");
        }

    } while (choice != 4);

    setColor(14);
    cout << "\nExiting... Thank You!\n";

    return 0;
}

//      Delhi
//     /     \ 
// (5)/       \(4)
//   /         \ 
// Jaipur      Chandigarh
//  |             |
//  (8)          (6)
//   |            |
// Mumbai-------Lucknow
//         (7)