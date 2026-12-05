#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

class CampusNavigator {
private:
    // (a) Graph: Adjacency List storing {neighbor_id, distance_in_meters}
    vector<vector<pair<int, int>>> adj;

    // (c) Hashing: Map landmark names to integer node IDs
    unordered_map<string, int> nameToId;
    vector<string> idToName;

public:
    void addLandmark(const string& name) {
        if (nameToId.find(name) == nameToId.end()) {
            int id = idToName.size();
            nameToId[name] = id;
            idToName.push_back(name);
            adj.push_back({});
        }
    }

    void addPath(const string& from, const string& to, int distance) {
        addLandmark(from);
        addLandmark(to);
        int u = nameToId[from];
        int v = nameToId[to];
        adj[u].push_back({v, distance});
        adj[v].push_back({u, distance}); // Undirected (bidirectional) path
    }

    // (b) BFS: Check if all landmarks are reachable from the first landmark
    bool checkConnectivity() {
        if (idToName.empty()) return true;

        int n = idToName.size();
        vector<bool> visited(n, false);
        queue<int> q;

        q.push(0);
        visited[0] = true;
        int count = 0;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            count++;

            for (auto& edge : adj[curr]) {
                int next = edge.first;
                if (!visited[next]) {
                    visited[next] = true;
                    q.push(next);
                }
            }
        }
        return count == n;
    }

    // (d) Sorting: Display all landmarks in alphabetical order
    void displaySortedLandmarks() {
        vector<string> sorted = idToName;
        sort(sorted.begin(), sorted.end());

        cout << "\n--- PES Modern College Landmarks ---\n";
        for (const string& name : sorted) {
            cout << "- " << name << "\n";
        }
    }

    // (d) Searching: Binary Search to check if a landmark exists
    bool searchLandmark(const string& target) {
        vector<string> sorted = idToName;
        sort(sorted.begin(), sorted.end());
        return binary_search(sorted.begin(), sorted.end(), target);
    }

    // Dijkstra's Algorithm: Find and display the shortest path
    void shortestPath(const string& startName, const string& endName) {
        if (nameToId.find(startName) == nameToId.end() || nameToId.find(endName) == nameToId.end()) {
            cout << "\nError: One or both landmarks do not exist.\n";
            return;
        }

        int start = nameToId[startName];
        int end = nameToId[endName];
        int n = idToName.size();

        vector<int> dist(n, INT_MAX);
        vector<int> parent(n, -1);

        // Min-heap: {distance, node_id}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u]) continue;
            if (u == end) break;

            for (auto& edge : adj[u]) {
                int v = edge.first;
                int weight = edge.second;

                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[end] == INT_MAX) {
            cout << "\nNo path found between " << startName << " and " << endName << ".\n";
            return;
        }

        // Reconstruct path
        vector<string> path;
        for (int curr = end; curr != -1; curr = parent[curr]) {
            path.push_back(idToName[curr]);
        }
        reverse(path.begin(), path.end());

        cout << "\nShortest Distance: " << dist[end] << " meters\n";
        cout << "Route: ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << "\n";
    }
};

int main() {
    CampusNavigator campus;

    // Sample campus layout (distances in meters)
    campus.addPath("Main Gate", "Parking", 40);
    campus.addPath("Main Gate", "Admin Office", 70);
    campus.addPath("Parking", "Canteen", 100);
    campus.addPath("Admin Office", "Library", 50);
    campus.addPath("Admin Office", "Computer Lab", 90);
    campus.addPath("Library", "Classrooms", 60);
    campus.addPath("Computer Lab", "Classrooms", 30);
    campus.addPath("Canteen", "Classrooms", 80);

    int choice;
    string start, end, query;

    while (true) {
        cout << "\n=== PES Modern College Campus Navigator ===\n";
        cout << "1. List All Landmarks (Sorted)\n";
        cout << "2. Search Landmark\n";
        cout << "3. Find Shortest Path (Dijkstra)\n";
        cout << "4. Check Campus Connectivity (BFS)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Clear input buffer

        if (choice == 1) {
            campus.displaySortedLandmarks();
        } else if (choice == 2) {
            cout << "Enter landmark name: ";
            getline(cin, query);
            if (campus.searchLandmark(query))
                cout << "Found: '" << query << "' is on campus.\n";
            else
                cout << "Not Found: '" << query << "' does not exist.\n";
        } else if (choice == 3) {
            cout << "Enter starting landmark: ";
            getline(cin, start);
            cout << "Enter destination landmark: ";
            getline(cin, end);
            campus.shortestPath(start, end);
        } else if (choice == 4) {
            if (campus.checkConnectivity())
                cout << "\nStatus: The campus map is fully connected.\n";
            else
                cout << "\nStatus: Some landmarks are disconnected.\n";
        } else if (choice == 5) {
            break;
        } else {
            cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}