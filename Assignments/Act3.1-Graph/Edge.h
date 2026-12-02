#pragma once

using namespace std;

// arco del grafo: va de source a target y tiene un peso
template <typename T>
struct Edge {
    T source;
    T target;
    int weight;
    Edge() : source(), target(), weight(0) {};
    Edge(T source, T target, int weight) : source(source), target(target), weight(weight) {};
};
