#include <stdio.h>
#include <limits.h>

#define MAX_VERTICES 100
#define INFINITO 99999

char *aeroportos[] = {
    "Aracaju",
    "Maceio",
    "Recife",
    "Joao Pessoa",
    "Natal",
    "Fortaleza",
    "Teresina",
    "Sao Luis",
    "Salvador"
};

int minDistance(int dist[], int sptSet[], int vertices) {
    int min = INFINITO, minIndex = -1;

    for (int v = 0; v < vertices; v++) {
        if (!sptSet[v] && dist[v] < min) {
            min = dist[v];
            minIndex = v;
        }
    }

    return minIndex;
}

void printSolution(int dist[], int vertices) {
    printf("\nMenores distancias saindo de Aracaju:\n\n");

    for (int i = 0; i < vertices; i++) {
        if (dist[i] == INFINITO) {
            printf("%s: Sem caminho\n", aeroportos[i]);
        } else {
            printf("%s: %d km\n", aeroportos[i], dist[i]);
        }
    }
}

void dijkstra(int graph[MAX_VERTICES][MAX_VERTICES],
              int src, int vertices) {

    int dist[MAX_VERTICES];
    int sptSet[MAX_VERTICES];

    for (int i = 0; i < vertices; i++) {
        dist[i] = INFINITO;
        sptSet[i] = 0;
    }

    dist[src] = 0;

    for (int count = 0; count < vertices - 1; count++) {

        int u = minDistance(dist, sptSet, vertices);

        if (u == -1) {
            break;
        }

        sptSet[u] = 1;

        for (int v = 0; v < vertices; v++) {

            if (!sptSet[v] &&
                graph[u][v] != INFINITO &&
                dist[u] != INFINITO &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printSolution(dist, vertices);
}

int main() {

    int vertices = 9;
    int graph[MAX_VERTICES][MAX_VERTICES];

    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            if (i == j) {
                graph[i][j] = 0;
            } else {
                graph[i][j] = INFINITO;
            }
        }
    }

    // Distancias ilustrativas entre aeroportos
    graph[0][1] = 200;
    graph[0][8] = 280;
    graph[1][2] = 190;
    graph[2][3] = 110;
    graph[3][4] = 150;
    graph[4][5] = 435;
    graph[5][6] = 495;
    graph[6][7] = 330;
    graph[8][2] = 650;
    graph[8][6] = 1000;

    // Aracaju como vertice de origem
    int source = 0;

    dijkstra(graph, source, vertices);

    return 0;
}