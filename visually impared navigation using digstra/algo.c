#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define V 8

const char *locations[V] = {
    "ParaMedical", "CS/IT", "Ground", "Gate 1",
    "Btec", "Nursing Building", "Old MCA", "Gate 2"
};


int graph[V][V] = {
    { 0, 10, 0,  0,  0,  0,  0,  0 }, 
    {10,  0,50, 40,  0,  0,  0,  0 },
    { 0, 50, 0,  0, 40,  0,  0,  0 }, 
    { 0, 40, 0,  0, 40, 30, 0,  0 },  
    { 0,  0,40, 40,  0,  0, 60,  0 }, 
    { 0,  0, 0, 30,  0,  0,  0,120 }, 
    { 0,  0, 0,  0, 60,  0,  0, 80 }, 
    { 0,  0, 0,  0,  0,120, 80,  0 }  
};

int minDistance(int dist[], int visited[]) {
    int min = INT_MAX, min_index = -1;
    for (int v = 0; v < V; v++)
        if (!visited[v] && dist[v] <= min)
            min = dist[v], min_index = v;
    return min_index;
}

void printPath(int parent[], int j) {
    if (parent[j] == -1) {
        printf("%s", locations[j]);
        return;
    }
    printPath(parent, parent[j]);
    printf("  to  %s", locations[j]);
}

void getPathString(int parent[], int j, char *buffer) {
    if (parent[j] == -1) {
        strcat(buffer, locations[j]);
        return;
    }
    getPathString(parent, parent[j], buffer);
    strcat(buffer, " to ");
    strcat(buffer, locations[j]);
}

void speak(const char *text) {
    char command[2000];
    snprintf(command, sizeof(command),
        "powershell -Command \"Add-Type -AssemblyName System.Speech;"
        "$speak = New-Object System.Speech.Synthesis.SpeechSynthesizer;"  
        "$speak.Speak('%s');\"", text);
    system(command);
}

void dijkstra(int src, int dest) {
    int dist[V], visited[V], parent[V],i,u,j;

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
        parent[i] = -1;
    }

    dist[src] = 0;

    for ( i = 0; i < V - 1; i++) {
         u = minDistance(dist, visited);
        if (u == -1) break;
        visited[u] = 1;

        for ( j = 0; j < V; j++) {
            if (!visited[j] && graph[u][j] && dist[u] != INT_MAX &&
                dist[u] + graph[u][j] < dist[j]) {
                dist[j] = dist[u] + graph[u][j];
                parent[j] = u;
            }
        }
    }

    printf("\nShortest distance from %s to %s: %d meters\n", locations[src], locations[dest], dist[dest]);
    printf("Path: ");
    printPath(parent, dest);
    printf("\n");

    
    char pathStr[512] = "";
    getPathString(parent, dest, pathStr);

    char message[768];
    snprintf(message, sizeof(message),
        "ok!The shortest distance from %s to %s is %d meters. The path is: %s and you are at your destination .",
        locations[src], locations[dest], dist[dest], pathStr);
    speak(message);
}

int main() {
    int src, dest;

    char guide[500];
    snprintf(guide, sizeof(guide),
        "Hello there! Im an AI assistant here to help you navigate.");
    speak(guide);

    printf("Campus Locations:\n");
    for (int i = 0; i < V; i++) {
        printf("  %d - %s\n", i, locations[i]);
    }

    char speech[2000];
    snprintf(speech, sizeof(speech),
        "press 0 for paramedical ,1 for CSIT, 2 for Ground ,3 for gate 1, 4 for BBtec ,5 for nurcing building ,6 for old MCA and 7 for gate 2");
    speak(speech);

    char again[500];
    snprintf(again, sizeof(again),
        "enter the place number where you are :");
    speak(again);
    printf("\nEnter source node number (0-7): ");
    scanf("%d", &src);
    

    char againn[500];
    snprintf(againn, sizeof(againn),
        "great! now enter the place number you want to go  :");
    speak(againn);
    printf("Enter destination node number (0-7): ");
    scanf("%d", &dest);
    


    if (src < 0 || src >= V || dest < 0 || dest >= V) {
        printf("Invalid node numbers. Please enter between 0 and 7.\n");
        char ouup[500];
    snprintf(ouup, sizeof(ouup),
        "oooppss!  no such place exist ");
    speak(ouup);
        return 1;
    }

    dijkstra(src, dest);
    
    char thank[500];
    snprintf(thank, sizeof(thank),
        "Its been a pleasure assisting you!  I hope I was able to help");
    speak(thank);

    return 0;
}
