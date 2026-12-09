#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>
#include <iostream>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    if (containsVertex(vertex)) return false;
    std::unordered_map<Vertex, int> noedge;
    adjacency_.insert(std::pair(vertex, noedge));
    return true;
    throw std::logic_error("Student implementation required: addVertex");
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (!containsVertex(from)) return false;
    if (containsEdge(from, to)) return false;
    adjacency_.find(from)->second.insert({to, weight});
    return true;
    throw std::logic_error("Student implementation required: addEdge");
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (!containsVertex(vertex)) return false;
    for (auto e : adjacency_) {
        removeEdge(vertex, e.first);
        removeEdge(e.first, vertex);
    } adjacency_.erase(adjacency_.find(vertex));
    return true;
    throw std::logic_error("Student implementation required: removeVertex");
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (!containsVertex(to)) return false;
    if (!containsEdge(from, to)) return false;
    auto it = adjacency_.find(from);
    it->second.erase(it->second.find(to));
    return true;
    throw std::logic_error("Student implementation required: removeEdge");
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return (adjacency_.find(vertex) != adjacency_.end());
    throw std::logic_error("Student implementation required: containsVertex");
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from)) return false;
    auto it = adjacency_.find(from)->second;
    return (it.find(to) != it.end());
    throw std::logic_error("Student implementation required: containsEdge");
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    if (!containsVertex(vertex)) return {};
    std::vector<Graph::Vertex> adj;
    for (auto e : adjacency_.find(vertex)->second) adj.push_back(e.first); //out neighbors only
    /* collect in neighbors
    for (auto i = weights_.begin(); i != weights_.end(); i++) {
        if (i->first.second == vertex) {
            bool found = false;
            for (auto ex : adj) {
                if (ex == i->first.first) found = true; break;
            } if (!found) adj.push_back(i->first.first);
        }
    } */
    return adj;
    throw std::logic_error("Student implementation required: neighbors");
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    if (!containsEdge(from,to)) return 0;
    return adjacency_.find(from)->second.find(to)->second;
    throw std::logic_error("Student implementation required: weight");
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    if (!containsVertex(vertex)) return 0;
    std::size_t count = 0;
    for (auto e : adjacency_) {
        if (e.second.find(vertex) != e.second.end()) count ++;
    } return count;
    throw std::logic_error("Student implementation required: inDegree");
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    if (!containsVertex(vertex)) return 0;
    std::size_t count = 0;
    for (auto e : adjacency_.find(vertex)->second) count++;
    return count;
    throw std::logic_error("Student implementation required: outDegree");
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    if (!containsVertex(start)) return {};
    std::vector<Graph::Vertex> queue = {start};
    std::vector<Graph::Vertex> visits = {start};
    std::unordered_map<Graph::Vertex, bool> visited = {{start, true}};
    while (!queue.empty()) {
        auto it = adjacency_.find(queue.front());
        for (auto e : it->second) {
            if (visited.find(e.first) != visited.end()) continue; //skip if visited
            visits.push_back(e.first); 
            queue.push_back(e.first);
            visited[e.first] = true;
        } queue.erase(queue.begin());
    } return visits; //WARNING: no continuity in disconnected graph
    throw std::logic_error("Student implementation required: bfs");
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start)) return {};
    std::vector<Graph::Vertex> visits;
    std::vector<Graph::Vertex> stack = {start};
    std::unordered_map<Graph::Vertex, bool> visited = {{start, true}};
    while (!stack.empty()) {
        Graph::Vertex cur = stack.back();
        visits.push_back(cur);
        stack.pop_back();
        for (Graph::Vertex n : neighbors(cur)) {
            if (visited.find(n) == visited.end()) {
                stack.push_back(n);
                visited.insert({n, true});
            }
        }
    } return visits;
    throw std::logic_error("Student implementation required: dfs");
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from)) return false;
    if (!containsVertex(to)) return false;
    for (auto e : bfs(from)) {
        if (e == to) return true;
    } return false;
    throw std::logic_error("Student implementation required: hasPath");
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!hasPath(from, to)) return {};
    //dijkstra-ish
    std::vector<std::pair<std::vector<Graph::Vertex>, int>> distances = {{{from}, 0}};
    std::unordered_map<Graph::Vertex, bool> visited = {{from, true}};
    std::pair<std::vector<Graph::Vertex>, int> shortest = {{}, 999999}; //set to +inf
    int dist = 0;
    std::vector<std::vector<Graph::Vertex>> queue = {{from}};
    while (!queue.empty()) {
        std::vector<Graph::Vertex> cur = queue.front();
        queue.erase(queue.begin());
        std::vector<Graph::Vertex> path = cur;
        for (auto e : adjacency_.find(cur.back())->second) {
            path.push_back(e.first);
            auto it = distances.end();
            while (it != distances.begin()) { // should be among the most recent if exists, so iterate backward
                it--;
                if (it->first == cur) break;
            }
            if (it != distances.begin() || distances[0].first == cur) { // only exists if path still shorter than shortest
                dist = e.second + it->second;
                if (dist < shortest.second) { //do not waste space on paths longer than shortest
                    distances.push_back({path, dist}); 
                } if (e.first == to) { //found a path
                    if (shortest.first.empty() || dist < shortest.second) shortest = {path, dist};
                }
                if (visited.find(cur.back()) != visited.end()) { //loop prevention
                    visited.insert({cur.back(), true});
                    queue.push_back(path);
                }
            }  path.pop_back(); //reuse of path
        }
    } return shortest.first;
    throw std::logic_error("Student implementation required: shortestPath");
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    //return {{}};
    if (adjacency_.empty()) return {{}};
    std::vector<std::vector<Graph::Vertex>> SCCs;
    std::unordered_map<Graph::Vertex, bool> visited;
    std::vector<Graph::Vertex> finOrder;
    std::vector<Graph::Vertex> dfsStack;
    for (auto i = adjacency_.begin(); i != adjacency_.end(); i++) { //dfs with finished order tracking
        if (visited.find(i->first) != visited.end()) continue;
        dfsStack.push_back(i->first);
        visited.insert({i->first, true});
        while (!dfsStack.empty()) {
            Graph::Vertex cur = dfsStack.back();
            std::size_t siz = dfsStack.size();
            for (Graph::Vertex next : neighbors(cur)) {
                if (visited.find(next) == visited.end()) {
                    visited.insert({next, true});
                    dfsStack.push_back(next);
                }
            } if (siz == dfsStack.size()) {
                finOrder.push_back(cur);
                dfsStack.pop_back();
            }
        }
    } Graph reverse = transpose();
    visited.clear();
    while (!finOrder.empty()) {
        std::vector<Graph::Vertex> scc = reverse.dfsVisit(finOrder.back(), visited);
        SCCs.push_back(scc);
        for (Graph::Vertex node : scc) finOrder.pop_back(); //should probably test if those nodes are actually in stack top
    } return SCCs;
    throw std::logic_error("Student implementation required: stronglyConnectedComponents");
}

bool Graph::isStronglyConnected() const {
    std::vector<std::vector<Graph::Vertex>> sccs = stronglyConnectedComponents();
    return (!sccs.empty() && sccs[0].size() == adjacency_.size()); // has scc and covers the entire graph
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    std::vector<Graph::Vertex> visits;
    for (Graph::Vertex next : neighbors(vertex)) {
        if (visited.find(next) == visited.end()) {
            visited.insert({next, true});
            visits.push_back(vertex);
            std::vector<Graph::Vertex> branch = dfsVisit(next, visited);
            for (Graph::Vertex node : branch) visits.push_back(node);
        }
    } return visits;
    throw std::logic_error("Student implementation required: dfsVisit");
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    throw std::logic_error("Student implementation required: topologicalOrder");
}

Graph Graph::transpose() const {
    Graph transposed = Graph();
    for (auto start : adjacency_) transposed.adjacency_.insert({start.first, {}});
    for (auto start : adjacency_) {
        for (auto edge : start.second) {
            transposed.adjacency_.find(edge.first)->second.insert({start.first, edge.second});
        }
    } return transposed;
    throw std::logic_error("Student implementation required: transpose");
}
