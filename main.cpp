#include<ncurses.h>
#include<fstream>
using namespace std;
class MinHeap;
class Graph;
class TrafficSignal;
class CongestionHashTable;
class EmergencyQueue;

class MinHeap{
    int left(int i);
    int right(int i);
    int parent(int i);
    void heapify(int i);
public:
    struct HeapQueueNode{
        int distance; //distance to the vertex
        char vertex; 
    };
    HeapQueueNode* heapArr;
    int capacity;
    int size;
    MinHeap(int cap);
    int getMaxInt() const;
    ~MinHeap();
    void insert(int dist, char vert);
    HeapQueueNode extractMin();
    bool isEmpty() const;
};
struct GraphNode{
    int weight;
    char name;
    GraphNode* adjacent;
    GraphNode* next;
    GraphNode(int w,char n):weight(w),name(n),adjacent(nullptr),next(nullptr){}
};

class Graph{
    GraphNode* list;
public:
    Graph();
    void loadFromFile(std::string fileName);
    void display() const;
    void displayBlockedRoads() const;
    void setAdjacent(int weight,GraphNode* vertex,char adjacent);
    void setRoadClosures(std::string file);
    void setVertex(char name);
    GraphNode* searchVertex(char name);
    GraphNode* searchAdjacent(GraphNode* adjList,char name);
    void blockRoad(char st, char en);
    std::string getAdjacencyList(char adj);
    void clearGraph();
    void vehicleRouting(char start, char end,int maxVert, TrafficSignal &signals);
    void vehicleRoutingUsingFile(std::string file, TrafficSignal &signals);
    ~Graph();

};

class TrafficSignal{

    struct Intersection{

        char name;
        bool isGreen;

        //time is represented in seconds
        int timeCounter; //variable to keep track of the time passed
        int totalTime; //original green time of the intersection
        int timeIncrement; //the value by which the green time was changes

        Intersection(char _name, int _totalTime);
        Intersection();

        void operator= (const Intersection &i);

    };

    CongestionHashTable& congestion;

    int intersectionArrSize;

    Intersection *intersections;

    int getRandomValue(int min, int max) const;

    public:

    TrafficSignal(CongestionHashTable& _congestion);

    ~TrafficSignal();

    void readTrafficSignalFile (std::string filename , WINDOW *win ) ;

    void reduceCongestion(char name, int extraCars, bool turnGreenInstantly = false);

    void updateTime(Graph& g); //update all the traffic lights time by 1 second

    void updateCongestion(int numOfRoads); //this will pick random roads and remove or add cars to it to simulate traffic flow

    void displayTraffic(WINDOW *win, int &line, int col) const; //line is the variable storing current line in the window

    void displaySignals(WINDOW *win, int &line,int col, bool refreshWindow = true) const;

    float getRedTimeLeft( char intersectionName ) const;

};

struct Road {

    char intersection1;
    char intersection2;

    Road () ; //to create an empty intersection road indicated by NUL

    Road (char inter1, char inter2) ;

    bool operator==(const Road& other) const ;
    void operator=(const Road& other) ;

} ;

class CongestionHashTable {

    struct HashNode {

        Road key;
        int carsOnRoad;
        HashNode *next;

        HashNode (const Road& k, int v);

        void print(WINDOW *win, int &line) const;

    } ;

    //using chaining to overcome collisons of indexes
    HashNode **table ; // Dynamic array of pointers to linked lists i.e each index will be a linked list
    int arraySize ;
    int congestionThreshold ; // A road is considered congested if num of cars on it are greater than this
    int numOfRoads; //the number of roads set in the hashTable

    public:

    CongestionHashTable ( int congestionThreshold = 20, int size = 101) ; // using a prime number to get less collisions

    ~CongestionHashTable () ;

    void readFile(std::string fileName, WINDOW *win);

    int hash ( const Road& road) const;

    void insert ( char intersection1, char intersection2 , int carsOnRoad ) ;

    bool remove ( char intersection1, char intersection2 ) ;

    int getNumOfCars ( char intersection1 ,char intersection2 ) const ;

    int getSize() const;

    int getConThreshold() const;

    void displayRoadCongestion (WINDOW *win) const ;

    void updateRoad ( char intersection1, char intersection2, int carsOnRoad ) ;

    Road getRoadAtIndx( int indx ) const;

    Road getRoadLinearProbing( int indx ) const; //get the value using linear probing

    int getNumOfRoads() const;

};

class EmergencyQueue
{
    struct EmergencyNode
    {
        string vehicleId;
        char startPoint;
        char endPoint;
        // 30 is for high, 15 is for medium ,and 0 is for medium
        int priorityLevel;
        EmergencyNode* next;
        EmergencyNode(){}
        EmergencyNode(int pLevel): priorityLevel(pLevel){}
        EmergencyNode(string vId, char startP, char vendPoint, int pLevel):next(nullptr){
            vehicleId = vId;
            startPoint = startP;
            endPoint = vendPoint;
            priorityLevel = pLevel;
        }
    };
    int calculatePriorityLevel(string Priority)const;
    EmergencyNode *EmergencyQueueList;
public:
    EmergencyQueue();
    void insertInEmergencyQueue(string vId, char startP, char vendPoint, string pLevel);
    void deletEmergencyQueue();
    ~EmergencyQueue();
    void removeFromEmergencyQueue();
    void loadFromEmergencyCsv(string fileName);
    EmergencyNode* getTop()const;
    bool isEmergencyQueueEmpty()const;
    void executeEmergencyVehicles(Graph* g);
    void aStarAlgorithm(char start, char end, string vehicleId, Graph* g);
    int getMaxInt()const; 
    int heuristicFunction(char start, char end,int edgeWeight)const;
    void insertAtEndInEmergencyQueue(string vId, char startP, char vendPoint, int plevel);
    void displayAStarPath(char* parent, char start, char end, string vehicleId, int cost);
};
 

MinHeap::MinHeap(int cap):capacity(cap),size(0){
    heapArr = new HeapQueueNode[capacity];
}

MinHeap::~MinHeap(){
    delete[] heapArr;
}

int MinHeap::left(int i){
    return (2*i+1);
}

int MinHeap::right(int i){
    return (2*i+2);
}
int MinHeap::parent(int i){
    return ((i-1)/2);
}

void MinHeap::heapify(int i){
    int smallest = i;
    //gets left child of i
    int l = left(i);
    //gets right child of i
    int r = right(i);
    //checks if left child has a smaller distance than the existing smallest distance and replaces it
    if (l < size && heapArr[l].distance < heapArr[smallest].distance)
            smallest = l;
    //checks if the right child has a smaller distance than the existing smallest distance and replaces it
    if (r < size && heapArr[r].distance < heapArr[smallest].distance)
        smallest = r;
    //if smallest has been replaced from i, we replace it in our min heap recursively.
    if (smallest != i) {
        HeapQueueNode temp = heapArr[i];
        heapArr[i] = heapArr[smallest];
        heapArr[smallest] = temp;
        heapify(smallest);
    }
}

void MinHeap::insert(int dist, char vert){
    if(size >= capacity){
        return;
    }
    //get the last index
    int i = size++;
    //store anonymous object into heap
    heapArr[i] = {dist,vert};
    //fixing the min heap property from the last index upto the first
    while (i != 0 && heapArr[parent(i)].distance > heapArr[i].distance) {
        HeapQueueNode temp = heapArr[i];
        heapArr[i] = heapArr[parent(i)];
        heapArr[parent(i)] = temp;
        i = parent(i);
    }

}

int MinHeap::getMaxInt() const{
    return (1 << (sizeof(int) * 8 - 1)) - 1;
}

MinHeap::HeapQueueNode MinHeap::extractMin(){
    if(size == 0){
        //if queue is empty return object with infinite distance and no vertex
        return {getMaxInt(),'\0'};
    }
    //if heap only has 1 element, return that element
    if(size == 1){
        return heapArr[--size];
    }
    HeapQueueNode root = heapArr[0];
    //replace root with last element
    heapArr[0] = heapArr[--size];
    //recursively heapify the heap
    heapify(0);
    return root;
}


bool MinHeap::isEmpty() const{
    return (size == 0);
}

Graph::Graph():list(nullptr){}

void Graph::clearGraph(){
    GraphNode* current = list;
    while(current){
        //gets adjacent list to current node
        GraphNode* adjacent = current->adjacent;
        //empties the adjacent list
        while(adjacent){
            GraphNode* temp = adjacent->next;
            delete adjacent;
            adjacent = temp;
        }
        //deletes current node
        GraphNode* temp = current->next;
        delete current;
        current = temp;
    }
    list = nullptr;
}

Graph::~Graph(){
    clearGraph();
}

GraphNode* Graph::searchVertex(char name){
    GraphNode* current = list;
    //iterate through vertex list
    while(current){
        //if vertex is found return it
        if(current->name == name){
            return current;
        }
        current = current->next;
    }
    //if vertex is not found return null
    return nullptr;
}

GraphNode* Graph::searchAdjacent(GraphNode* adjList, char name){
    GraphNode* current = adjList;
    while(current){
        if(current->name == name){
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void Graph::setAdjacent(int weight, GraphNode* vertex,char adjacent){
    if(!vertex){
        return;
    }
    GraphNode* adjList = vertex->adjacent;
    if(adjList == nullptr){
        vertex->adjacent = new GraphNode(weight,adjacent);
        return;
    }
    //iterate through adjacent list and insert at end
    while(adjList->next){
        adjList = adjList->next;
    }
    adjList->next = new GraphNode(weight,adjacent);
    
}

void Graph::display() const{
    GraphNode* vertex = list;
    int r = 3;
    mvprintw(0,0,"===== City Traffic Network =====");
    mvprintw(1,0,"Vertex -> Adjacent vertices");
    while(vertex){
        int c = 0;
        mvprintw(r,c,"%c -> ",vertex->name);
        c += 5;
        GraphNode* adjList = vertex->adjacent;
        while(adjList){
            mvprintw(r,c,"(%c, %d)",adjList->name,adjList->weight);
            c += 10;
            adjList = adjList->next;
        }
        vertex = vertex->next;
        r += 1;
    }

    refresh();
}

void Graph::displayBlockedRoads() const{
    GraphNode* vertex = list;
    int r = 2;
    mvprintw(0,0,"===== Blocked Roads =====");
    while(vertex){
        GraphNode* adjList = vertex->adjacent;
        while(adjList){
            if(adjList->weight == 1000){
                mvprintw(r,0,"%c -> %c",vertex->name,adjList->name);
                r+= 1;
            }
            adjList = adjList->next;
        }
        vertex = vertex->next;
    }

    refresh();
}

void Graph::setVertex(char name){
    GraphNode* current = list;
    //if first vertex, simply insert
    if(current == nullptr){
        list = new GraphNode(0,name);
        return;
    }
    //else iterate through the vertex list
    while(current->next){
        //if vertex already exists, return
        if(current->name == name){
            return;
        }
        current = current->next;
    }
    //insert at end of vertex list
    current->next = new GraphNode(0,name);
}


void Graph::loadFromFile(std::string fileName){
    std::fstream fileHandler(fileName, std::ios::in);
    if(!fileHandler){
        erase();
        mvprintw(0,0,"File not found!");
        refresh();
        return;
    }
    std::string data;
    getline(fileHandler,data); //to skip the headers
    while(!fileHandler.eof()){
        //get vertex name
        getline(fileHandler,data,',');
        if(data.empty()) continue;
        char vertexName = data[0];
        //search if vertex exists
        GraphNode* vertex = searchVertex(vertexName);
        //get adjacent name
        getline(fileHandler,data,',');
        if(data.empty()) continue;
        char adjacentName = data[0];
        //get weight
        getline(fileHandler,data,'\n');
        if(data.empty()) continue;
        //convert weight
        int weight = stoi(data);
        //if vertex does not exist, set vertex then get it
        if(vertex == nullptr){
            setVertex(vertexName);
            vertex = searchVertex(vertexName);
        }

        setAdjacent(weight,vertex,adjacentName);

    }
    fileHandler.close();
}   

void Graph::setRoadClosures(std::string file){
    std::fstream fileHandler(file,std::ios::in);
    if(!fileHandler){
        erase();
        mvprintw(0,0,"File not found!");
        refresh();
        return;
    }
    std::string data;
    getline(fileHandler,data); //to skip the headers
    while(!fileHandler.eof()){
        //get vertex name
        getline(fileHandler,data,',');
        if(data.empty()) continue;
        char vertexName = data[0];
        //search if vertex exists
        GraphNode* vertex = searchVertex(vertexName);
        //get adjacent name
        getline(fileHandler,data,',');
        if(data.empty()) continue;
        char adjacentName = data[0];
        //closure type
        getline(fileHandler,data,'\n');
        if(data.empty()) continue;
        //if there is no closure then iterate to next value and do not change anything
        if(data == "Clear"){
            continue;
        }
        if(vertex){
            //if vertex exists in graph, search of its desired adjacent vertex
            GraphNode* adjacent = searchAdjacent(vertex->adjacent,adjacentName);
            //if adjacent vertex is found
            if(adjacent){
                //if the road is under repair, put the weight of road to 500
                if(data == "Under Repair"){
                    adjacent->weight = 500;
                }
                //if the road is blocked, put the weight of road to 1000
                else if(data == "Blocked"){
                    adjacent->weight = 1000;
                }
            }
        }
    }
    fileHandler.close();
}

void Graph::vehicleRouting(char start, char end, int maxVert, TrafficSignal &signals){
    MinHeap heap(maxVert);
    int distances[maxVert];
    char previous[maxVert];
    bool visited[maxVert];

    for (int i = 0; i < maxVert; ++i) {
        distances[i] = heap.getMaxInt(); //initialize with max int value
        previous[i] = '\0';     //intialize prev array with null characters
        visited[i] = false;     //mark all vertices as unvisited
    }

    //initialize start distance with 0
    distances[start-'A'] = 0;
    //push it in min heap
    heap.insert(0,start);
    while(!heap.isEmpty()){
        //extract min from the min heap
        MinHeap::HeapQueueNode current = heap.extractMin();
        //check if current vertex is visited or not
        if(visited[current.vertex-'A']){
            continue;
        }
        //if its not visited, put it in visited
        visited[current.vertex-'A'] = true;
        //if current is the end, we break the loop
        if(current.vertex == end){
            break;
        }
        //search if vertex exists in graph
        GraphNode* vertex = searchVertex(current.vertex);
        if(!vertex){
            continue;
        }

        GraphNode* adj = vertex->adjacent;
        //goes through adjacency list
        while(adj){
            if(visited[adj->name-'A']){
                adj = adj->next;
                continue;
            }

            //calculates new distance based on weights
            int newDist = distances[current.vertex-'A'] + adj->weight + signals.getRedTimeLeft(current.vertex);
            //if the new calculated distance is smaller than original distance we update the distance and update the parent
            if(newDist < distances[adj->name-'A']){
                distances[adj->name-'A'] = newDist;
                previous[adj->name-'A'] = current.vertex;
                //insert it into the min heap
                heap.insert(newDist,adj->name);
            }

            adj = adj->next;
        }
    }

    char path[maxVert];
    int index = 0;
    //get the path from the previous array
    for(char v = end; v != '\0'; v = previous[v-'A']){
        path[index++] = v;
        if(v == start){
            break;
        }
    }

    //if path is invalid
    if (path[index - 1] != start) {
        erase();
        mvprintw(0, 0, "No path found from %c to %c", start, end);
        refresh();
        getch();
        return;
    }


    erase();
    mvprintw(0, 0, "Shortest path from %c to %c:", start, end);

    for (int i = index - 1; i >= 0; --i) {
        printw(" %c", path[i]);
        if (i > 0) printw(" ->");
    }

    if (distances[end - 'A'] >= 100) {
        //display as float
        printw("\nTotal distance: %.2f minutes", distances[end - 'A'] / 100.0f);
    } 
    else {
        //display as int
        printw("\nTotal distance: %d minutes", distances[end - 'A']);
    }
    refresh();
    getch();
}

void Graph::blockRoad(char st, char en){
    GraphNode* intersection = searchAdjacent(searchVertex(st)->adjacent,en);
    if(intersection){
        intersection->weight = 1000;
    }
    else{
        erase();
        printw("No such intersection found!");
        refresh();
        napms(500);
    }
}

std::string Graph::getAdjacencyList(char adj){

    GraphNode* current = searchVertex(adj);
    std::string list = "";
    while(current){
        list += current->name;
        current = current->next;
    }
    return list;
}

void Graph::vehicleRoutingUsingFile(std::string file, TrafficSignal& signals){
    std::fstream fileHandler(file,std::ios::in);
    if(!fileHandler){
        erase();
        mvprintw(0,0,"File not found!");
        refresh();
        return;
    }
    std::string data;
    getline(fileHandler,data); //to skip the headers
    while(!fileHandler.eof()){
        //get vehicle name
        getline(fileHandler,data,',');
        if(data.empty()) continue;
        char vehicleName = data[0];
        //get start
        getline(fileHandler,data,',');
        if(data.empty()) continue;
        char start = data[0];
        //get end
        getline(fileHandler,data,'\n');
        if(data.empty()) continue;
        //convert weight
        char end = data[0];
        erase();
        vehicleRouting(start,end,27,signals);
        refresh();
    }

    fileHandler.close();

}

TrafficSignal::Intersection::Intersection(char _name, int _totalTime) : 

    name(_name) ,
    isGreen(false),
    timeCounter(0),
    totalTime(_totalTime),
    timeIncrement(0)

    {

        if(totalTime<0)
            totalTime = 1;

    }

TrafficSignal::Intersection::Intersection() :

    name(0),
    isGreen(false),
    timeCounter(0),
    totalTime(0),
    timeIncrement(0)

    {}


void TrafficSignal::Intersection::operator= (const Intersection &i) {

    name = i.name;
    isGreen = i.isGreen;
    timeCounter = i.timeCounter;
    totalTime = i.totalTime;
    timeIncrement = i.timeIncrement;

}


TrafficSignal::TrafficSignal(CongestionHashTable& _congestion) :

    congestion(_congestion),
    intersectionArrSize(128) //to store ascii from 0 - 127

{

    //this is a kind of hash map which will store the intersection info
    //at the index equal to the ascii of the name of the intersection
    intersections = new Intersection[intersectionArrSize];

    for(int i = 0;i<intersectionArrSize;i++){
        Intersection emptyIntersection; //make an empty intersection
        intersections[i] = emptyIntersection; //this indicates that the index is empty
    }

}

void TrafficSignal::readTrafficSignalFile(std::string filename, WINDOW *win) {

    std::string data;
    std::fstream signalFileHandler(filename, std::ios::in);
    if(!signalFileHandler){
        erase();
        mvwprintw(win, 0,0, (filename + " not found!").c_str() );
        refresh();
        return;
    }
    getline(signalFileHandler,data); //to skip the headers

    while(!signalFileHandler.eof()){

        //get intersection name
        getline(signalFileHandler,data,',');
        if(data.empty()) continue;
        char intersectionName = data[0];
        
        //convert the name to ascii to do indexing in the array
        int intrASCII = static_cast<int>(intersectionName);
        //get green time
        getline(signalFileHandler,data, '\n');
        if(data.empty()) continue;

        int greenTime = std::stoi(data.substr(0,2));

        if( (intersections[intrASCII]).name == 0 ){ //if the index is empty

            Intersection i(intersectionName, greenTime); //make an object for the intersection
            intersections[intrASCII] = i; //add to the array

        }

    }
    signalFileHandler.close();    

}

TrafficSignal::~TrafficSignal(){

    delete[] intersections;

}

int TrafficSignal::getRandomValue(int min, int max) const {

    srand(time(0));
    return min + (rand() % (max - min + 1));

}

void TrafficSignal::reduceCongestion(char name, int extraCars, bool turnGreenInstantly){

    if(name >=intersectionArrSize || name <0 ) //invalid name
        return;


    Intersection i = intersections[ static_cast<int>(name) ]; //get the intersection object

    if(extraCars <=0 ){ //this means there is no congestion
        //revert to original state
        i.timeIncrement = 0;
        return;
    }


    i.timeIncrement = extraCars * 2;

    if(extraCars >= 2*congestion.getConThreshold()) //if the road is very congested then turn the signal green instanltly
        turnGreenInstantly = true;

    if(turnGreenInstantly){
        i.isGreen = true;
        i.timeCounter = i.totalTime + i.timeIncrement;
        return;
    }


}

void TrafficSignal::updateTime(Graph &g){

    for (int i = 0 ; i < intersectionArrSize ; i++) { //loop through all intersections

        if( intersections[i].name != 0 ){ //if the index is not empty

            ((intersections[i]).timeCounter) -= 1; //reduce the elpased time

            if( intersections[i].timeCounter == 0 ) //if the green time is up, turn the light red
                intersections[i].isGreen = false;

            //if red time (which will be negative) is up i.e redtime == timeIncrement-totalTime 
            //timeIncrement-totalTime is used instead of just totalTime to reduce the red time when road is congested
            else if( intersections[i].timeCounter <= intersections[i].timeIncrement - intersections[i].totalTime  ){ 
                intersections[i].isGreen = true;
                intersections[i].timeCounter = intersections[i].totalTime + intersections[i].timeIncrement; //reset the time
            }

            //get the neighbours
            std::string neighbours = g.getAdjacencyList(intersections[i].name); //get the neightbours

            bool restoreTime = true;

            //go through each road that intersection is connected to
            for(char intersection : neighbours) {

                //get num of cars between the intersections
                int numOfCars = congestion.getNumOfCars(intersection, intersections[i].name);

                //if any of the roads is congested then dont restore time
                if(numOfCars >= congestion.getConThreshold()){
                    restoreTime = false;
                    break;
                }

            }

            if(restoreTime){

                intersections[i].timeIncrement = 0; //restore to default value

            }

        }

    }

}

void TrafficSignal::updateCongestion(int numOfRoads) {

    if(numOfRoads<=0 || numOfRoads>=congestion.getSize()) //input validation
        return;

    for  ( int i = 0 ; i < numOfRoads ; i++ ) {

        int randomIndx = getRandomValue(0, congestion.getSize()-1);
        Road road = congestion.getRoadLinearProbing(randomIndx); //get a random road through linear probing

        if(road.intersection1 == 0 || road.intersection2 == 0)
            continue;

        bool add = getRandomValue(0,1); //randomly add or remove cars
        int numOfCars = congestion.getNumOfCars ( road.intersection1, road.intersection2 ) ;
        int change = getRandomValue(0, numOfCars); //this will be added or subtracted from numOfCars on road

        if(add)
            numOfCars += change;
        else{
            //suppose cars are going from intersection1 to intersection2
            //only remove the cars from the road if the signal is green bcz cars can only move when signal is green duh
            if( intersections[static_cast<int>(road.intersection2)].isGreen )
                numOfCars -= change;
        }

        //update the value in the congestion table
        congestion.updateRoad( road.intersection1, road.intersection2, numOfCars ); 

        int extraCars = numOfCars - congestion.getConThreshold();
        reduceCongestion(road.intersection2, extraCars);
        
    }

}

void TrafficSignal::displayTraffic(WINDOW *win, int &line, int col) const {

    mvwprintw(win, line++, col, "=== Roads Congestion Status ===");

    //indexes will start at the ASCII of A in this hash map
    for (int indx = 'A', roadsFound = 0; indx < congestion.getSize() ;) {

        if( roadsFound >= congestion.getNumOfRoads() ) //if we have accessed all roads then break the loop
            break;

        //if the loop circles back to the starting index
        if(indx < 'A')
            break; 

        Road road = congestion.getRoadLinearProbing(indx); //get a pair through linear probing
        indx = congestion.hash(road) + 1; //get the index of the intersection we got through linear probing

        if(road.intersection1 == 0 || road.intersection2 == 0) //empty intersection
            continue;

        roadsFound++;



        mvwprintw(win, line++, col, ( "Road from " + std::string(1,road.intersection1) + " to " + std::string(1,road.intersection2) + " , Number of cars : " + std::to_string(congestion.getNumOfCars(road.intersection1, road.intersection2)) ).c_str());
        
    }

}

void TrafficSignal::displaySignals(WINDOW *win, int &line,int col, bool refreshWindow) const {


    mvwprintw(win, line++, col, "=== Traffic Signal Status ===");

    //supposing the intersection names are from A - Z
    for (char indx = 'A'; indx <= 'Z' ; indx++) {

        Intersection i = intersections[static_cast<int>(indx)];

        if(i.name == 0) //empty index
            continue;

        std::string strName = "";
        strName += i.name; 

        if ( i.isGreen )
            mvwprintw(win,line++, col, ("Name: " + strName + " Status : Green , Time Till Red : " + std::to_string(i.timeCounter) + "s").c_str());
        else {
            mvwprintw(win,line++, col, ("Name: " + strName + " Status : Red , Time Till Green : " + std::to_string(i.totalTime + i.timeCounter - i.timeIncrement) + "s").c_str());
        }
    }

}

float TrafficSignal::getRedTimeLeft( char intersectionName ) const {

    int indx = static_cast<int> (intersectionName);

    Intersection i = intersections[indx];

    if (i.name == 0)
        return -1; //intersection does not exist

    if(i.isGreen) //if the signal is green that means red time left is zero
        return 0.00f;

    int timeInSecs = i.timeCounter; 
    float timeInMins = 0.00f;

    timeInMins = (-1*timeInSecs)%100;

    return timeInMins;

}



Road::Road () :

    //make an empty intersection road
    intersection1(0),
    intersection2(0)

    {}

Road::Road ( char inter1, char inter2 ) :

        intersection1(inter1),
        intersection2(inter2)
         
        {}


bool Road::operator== ( const Road& other ) const {

    return intersection1 == other.intersection1 && intersection2 == other.intersection2;

}

void Road::operator= (const Road& other) {

    intersection1 = other.intersection1;
    intersection2 = other.intersection2;

}


CongestionHashTable::HashNode::HashNode ( const Road& k, int v ):

    key(k),
    carsOnRoad(v),
    next(nullptr)
    
    {
        if( carsOnRoad < 0 )
            carsOnRoad = 0;
    }

void CongestionHashTable::HashNode::print (WINDOW *win, int& line ) const {

    mvwprintw( win,line++, 1, "Intersection 1: %c", key.intersection1 );
    mvwprintw( win,line++, 1, "Intersection 2: %c", key.intersection2 );
    mvwprintw( win,line++, 1, "Cars on this road: %d", carsOnRoad );
    line++; // Add a blank line for better readability

}

CongestionHashTable::CongestionHashTable(int congestionThreshold, int size) :

    arraySize(size),
    congestionThreshold(congestionThreshold),
    numOfRoads(0)
    
    {

    if(arraySize <= 0)
        arraySize = 101;

    if(congestionThreshold <=0)
        congestionThreshold =1;

    table = new HashNode*[ arraySize ];

    for ( int i = 0; i < arraySize; i++ ) {

        table[i] = nullptr; //initialize all indexes to nullptr

    }

}

CongestionHashTable::~CongestionHashTable() {

    for (int i = 0; i < arraySize; i++) {

        HashNode* current = table[i];

        while (current) { 

            HashNode* temp = current;
            current = current -> next;
            delete temp;

        }

    }

    delete[] table;
    table = nullptr;

}

void CongestionHashTable::readFile(std::string fileName, WINDOW *win) {


    srand(time(0));

    std::fstream fileHandler(fileName, std::ios::in);
    if(!fileHandler){
        erase();
        mvwprintw(win, 0,0, (fileName + " not found!").c_str() );
        refresh();
        return;
    }

    std::string data;
    getline(fileHandler,data); //to skip the headers
    while(!fileHandler.eof()){

        //get intersection1 name
        getline(fileHandler,data,',');
        if(data.empty()) continue;
        char intersection1Name = data[0];

        //get intersection2 name
        getline(fileHandler,data,',');
        if(data.empty()) continue;
        char intersection2Name = data[0];


        getline(fileHandler,data,'\n'); //skip the travel time

        //generate random number of vehicles on road
        int numOfCars = rand() % (congestionThreshold + rand() % congestionThreshold);

        //add in the congestion table
        insert(intersection1Name, intersection2Name, numOfCars);
    }
    fileHandler.close();

}


//hash function
int CongestionHashTable::hash(const Road& road) const {

    return ( road.intersection1 + road.intersection2 ) % arraySize ; //sum of ASCII values of the name of intersections kept between 0 and arraySize - 1

}


void CongestionHashTable::insert ( char intersection1, char intersection2, int carsOnRoad ) {

    if (carsOnRoad < 0) {
        carsOnRoad = 0; // Prevent negative cars count
    }

    Road key(intersection1, intersection2);
    int index = hash(key);

    HashNode* current = table[index];

    while (current) { //loop till we find an empty node 


        //if key already exists in the linked list then do nothing
        if (current -> key == key)
            return;

        current = current -> next;

    }

    //if key does not exist then, insert new node at the head of the list
    HashNode* newNode = new HashNode(key, carsOnRoad);
    newNode->next = table[index];
    table[index] = newNode;
    numOfRoads++;
    
}


bool CongestionHashTable::remove ( char intersection1, char intersection2 ) {

    Road key(intersection1, intersection2);
    int index = hash(key);

    HashNode* current = table[index];
    HashNode* prev = nullptr;

    while (current) {

        if (current -> key == key) {

            if (prev) {
                prev->next = current->next;
            } 
            else {
                table[index] = current->next; //update head if first node is removed
            }

            delete current;
            numOfRoads--;
            return true;

        }

        prev = current;
        current = current->next;

    }

    //not found
    return false;

}

// Get the number of cars between two intersections
int CongestionHashTable::getNumOfCars (char intersection1, char intersection2) const {

    Road key(intersection1, intersection2);
    int index = hash(key);

    HashNode* current = table[index];

    while (current) {

        if (current -> key == key) {
            return current -> carsOnRoad; // Key found
        }

        current = current -> next;

    }

    return -1; //if intersection road was not found
}

int CongestionHashTable::getSize () const {

    return arraySize;

}

int CongestionHashTable::getConThreshold() const {

    return congestionThreshold;

}

void CongestionHashTable::displayRoadCongestion(WINDOW *win) const {

    bool isEmpty = true;
    HashNode* current = nullptr;
    int line = 1; //start printing at line 1 in the ncurses window

    mvwprintw(win, line++, 1, "=== Road Congestion Report ===");

    for (int i = 0; i < arraySize; i++) {

        current = table[i];

        while (current) {

            //print road data
            current->print(win,line);

            //highlight congested roads
            if (current->carsOnRoad >= congestionThreshold) {
                mvwprintw(win,line++, 1, "  --> CONGESTED (Cars: %d)", current->carsOnRoad);
            }

            current = current->next;
            isEmpty = false;

        }

    }

    if (isEmpty) {
        mvwprintw(win, line++, 1, "No road congestion data found.");
    }

}


void CongestionHashTable::updateRoad ( char intersection1, char intersection2, int carsOnRoad ) {

    if ( carsOnRoad < 0 )
        carsOnRoad = 0;

    Road key(intersection1, intersection2);
    int index = hash(key);

    HashNode* current = table[index];

    while (current) { //loop till the end of list

        //if key found then update
        if (current -> key == key) {

            current -> carsOnRoad = carsOnRoad ;
            return;

        }

        current = current->next;

    }
    
}

Road CongestionHashTable::getRoadAtIndx( int indx ) const{

    //indx out of range
    if ( indx >= arraySize || indx < 0 ){

        Road emptyRoad;
        return emptyRoad;

    }

    //no intersections exist at the index
    if ( table[indx] == nullptr ) {

        Road emptyRoad;
        return emptyRoad;

    }

    //get the node and return its key i.e Road
    return (table[indx])->key;

}


Road CongestionHashTable::getRoadLinearProbing( int indx ) const{

    if (indx >= arraySize || indx < 0) {
        return Road(); // Return an empty road
    }

   // Start probing from the given index
    for (int i = indx, steps = 0; steps < arraySize; i = (i + 1) % arraySize, steps++) {
        Road road = getRoadAtIndx(i);

        // If a valid road is found, return it
        if (road.intersection1 != 0 && road.intersection2 != 0) {
            return road;
        }
    }

    // If no valid road was found after probing the entire table, return an empty road
    return Road();

}

int CongestionHashTable::getNumOfRoads() const {

    return numOfRoads;

}

EmergencyQueue:: EmergencyQueue():EmergencyQueueList(nullptr){}

    
int EmergencyQueue:: calculatePriorityLevel(string Priority)const
{
    if (Priority == "High")
        return 30;
    else if (Priority == "Medium")
        return 15;
    else
        return 0;
}

void EmergencyQueue:: insertInEmergencyQueue(string vId, char startP, char vendPoint, string pLevel)
{
    EmergencyNode* newNode = new EmergencyNode( vId,startP,vendPoint,calculatePriorityLevel(pLevel));
    EmergencyNode* backup = EmergencyQueueList;

    /* 
        We have 2 cases to add at the head if the priority is greater or the list is empty
    */
    if (EmergencyQueueList == nullptr || newNode->priorityLevel > EmergencyQueueList->priorityLevel)  
    {

        newNode->next = EmergencyQueueList;
        EmergencyQueueList = newNode;
    }
    else{
        while (backup->next != nullptr && backup->next->priorityLevel >= newNode->priorityLevel)
        {
            backup = backup->next;
        }
        newNode->next = backup->next;
        backup->next = newNode;
    }  
}


//  to delete the whole queue
void EmergencyQueue:: deletEmergencyQueue(){
    EmergencyNode* backup;
    while (EmergencyQueueList != nullptr){
        backup = EmergencyQueueList;
        EmergencyQueueList = EmergencyQueueList->next;
        delete backup;

    }
    
}

EmergencyQueue:: ~EmergencyQueue(){
    deletEmergencyQueue();
}


void EmergencyQueue:: removeFromEmergencyQueue(){
    if (EmergencyQueueList == nullptr){
        erase();
        mvprintw(0,0,"Queue is empty!");
        refresh();
        napms(1000);
        return;
    }
    else{
        EmergencyNode* backup = EmergencyQueueList;
        EmergencyQueueList = EmergencyQueueList->next;
        delete backup;
    }
}

void EmergencyQueue::loadFromEmergencyCsv(string fileName){
    fstream fileHandler(fileName, ios::in);
    if(!fileHandler){
        erase();
        mvprintw(0,0,"Emergency Csv not found!");
        refresh();
        return;
    }
    string data;
    getline(fileHandler,data); //to skip the headers
    while(!fileHandler.eof()){
        getline(fileHandler,data);
        if (data[0] == ',')
        {
            break;
        }
        else
        {    // to check if the vehicle id is present in the file
            int j = 0;
            string vId = "",priorityLevel = "";
            char startPoint = ' ';
            char endPoint = ' ';
            for (int i = 0; data[i] != '\0'; i++)
            {
                if (data[i] == ',')
                {
                    j++;
                }
                else{
                    if (j == 0)
                    {
                        vId += data[i];   
                    }
                    else if (j == 1)
                    {
                        startPoint = data[i];
                    }
                    else if (j == 2)
                    {
                        endPoint = data[i];
                    }
                    else{
                        priorityLevel += data[i];
                    }
                }
            }
            insertInEmergencyQueue(vId,startPoint,endPoint,priorityLevel);
        }
    }
    fileHandler.close();
}

EmergencyQueue:: EmergencyNode* EmergencyQueue:: getTop()const{
    if (EmergencyQueueList == nullptr)
    {
        return nullptr;
    }
    else{
        return EmergencyQueueList;
    }
    
}

bool EmergencyQueue:: isEmergencyQueueEmpty()const{
    return EmergencyQueueList == nullptr;
}

int EmergencyQueue::getMaxInt() const
{
    return (1 << (sizeof(int) * 8 - 1)) - 1;
}

void EmergencyQueue::insertAtEndInEmergencyQueue(string vId, char startP, char vendPoint, int plevel){
        EmergencyNode* newNode = new EmergencyNode( vId,startP,vendPoint,plevel);
    EmergencyNode* backup = EmergencyQueueList;
    if (EmergencyQueueList == nullptr)
    {
        EmergencyQueueList = newNode;
    }
    else{
        while (backup->next != nullptr)
        {
            backup = backup->next;
        }
        backup = newNode;
    }
}

void EmergencyQueue::displayAStarPath (char* parent, char start, char end, string vehicleId, int cost) 
{
    char path[27];
    int pathIdx = 0;
    char current = end;

    while (current != '\0') 
    {
        path[pathIdx++] = current;
        current = parent[current - 'A'];//move to the parent of the current node
    }

    if (path[pathIdx - 1] != start) // the last node must be present in the array then path will be valid
    {
        printw( "No path found for vehicle %s from %c to %c \n\n ", vehicleId.c_str() , start,end);
        return;
    }

    printw("Vehicle %s  path: ",vehicleId.c_str());
    for (int i = pathIdx - 1; i >= 0; i--) 
    {
        printw(" %c  ", path[i]);
    }
    printw("\nTotal travel time: %d minutes\n", cost);
}

int EmergencyQueue::heuristicFunction(char start, char end,int weight)const
{
    return abs(start - end) + weight;
}


void EmergencyQueue::aStarAlgorithm( char start, char end, string vehicleId, Graph* g) 
{
    const int maxVertices = 27;
    struct aStarNode {
        bool closedList[27];//to mark those vertices who are vistied
        int gCost[27];//cost from start node to the end node
        int fCost[27];//esitmated total cost gcost + heuristic cost
        char parent[27];//Stores the parent of each node to reconstruct the shortest path.
        EmergencyQueue openList;//to store nodes to be explored, ordered by their fCost
    };
    aStarNode aStarNode1; 
    for (int i = 0; i < maxVertices; i++) 
    {
        aStarNode1.closedList[i] = false;
        aStarNode1.gCost[i] = this->getMaxInt();
        aStarNode1.fCost[i] = this->getMaxInt(); 
        aStarNode1.parent[i] = '\0';
    }
    int startIdx = start - 'A';//start index
    int endIdx = end - 'A';//end index
    aStarNode1.gCost[startIdx] = 0;// as the cost for itself is zero
    aStarNode1.fCost[startIdx] = this->heuristicFunction(start,end,0);
    aStarNode1.openList.insertAtEndInEmergencyQueue(vehicleId,start,end,aStarNode1.fCost[startIdx]);
    while (!aStarNode1.openList.isEmergencyQueueEmpty()) 
    {
        char current = (aStarNode1.openList.getTop()->startPoint);
        aStarNode1.openList.removeFromEmergencyQueue();
        int currentIdx = current - 'A';
        if (current == end)
        {
            this->displayAStarPath(aStarNode1.parent, start, end, vehicleId, aStarNode1.gCost[endIdx]);
            return;
        }
        aStarNode1.closedList[currentIdx] = true;// the node is visited

        GraphNode* currentNode = g->searchVertex(current);
        if (!currentNode)
        {
            printw("Error: Vertex %c is not found in the graph ",current);
            return;
        }
        GraphNode* edge = currentNode->adjacent;
        if (!currentNode)
        {
            printw("No adjacent vertex to  %c is  found in the graph ",current);
            return;
        }
        // set the direct weight from the start to the nodes that are neighbor to the current node
        while (edge) {
            int weight = edge->weight;
            if (weight == 500 || weight == 1000) // to skip those edges where the weight is 1000(blocked road) or 500(road is in repaird)
            {
                edge = edge->next;
                continue;
            }
            char neighbor = (edge->name);
            int neighborIdx = neighbor - 'A';

            if (aStarNode1.closedList[neighborIdx])
            {
                edge = edge->next;
                continue;
            }

            int tentativeGCost = aStarNode1.gCost[currentIdx] + weight;
            // tentative ocst to reach from start to the neighbor of the current node
            if (tentativeGCost < aStarNode1.gCost[neighborIdx]) 
            {
                //as gcost is infinity at start that will be updated till it become minimum
                aStarNode1.gCost[neighborIdx] = tentativeGCost;
                aStarNode1.fCost[neighborIdx] = tentativeGCost +this->heuristicFunction(current,neighbor,weight);
                aStarNode1.parent[neighborIdx] = current;
                aStarNode1.openList.insertAtEndInEmergencyQueue(vehicleId,neighbor,currentNode->name,aStarNode1.fCost[neighborIdx]);// using this as a FIFO order
            }
            edge = edge->next;
        }
    }       
    printw("No path found for vehicle %s from %c to %c \n", vehicleId.c_str(),start, end );
}

void EmergencyQueue::executeEmergencyVehicles(Graph* g){

    while ((!this->isEmergencyQueueEmpty()))
    {
        aStarAlgorithm(this->getTop()->startPoint, this->getTop()->endPoint ,this->getTop()->vehicleId ,g);
        this->removeFromEmergencyQueue();
        refresh();
        getch();
        erase();
    }
}

int main(){

    //ERRORS A RAHAY HAINNNNNNN😭😭😭😭😭
    WINDOW *win = initscr();
    noecho();               
    curs_set(0);            
    nodelay(stdscr, TRUE);  
    keypad(stdscr, TRUE); 
    int choice = -1;
    //make graph object
    Graph g;
    //load content from file into graph
    g.loadFromFile("./data/road_network.csv");
    g.setRoadClosures("./data/road_closures.csv");

    //assume the names of the intersection will be from A-Z which is total 27 names
    //for a road 2 of these inter. are needed so there are possible 27 * 27 = 729 cominations for the name of the road
    //we will use 727 as the size of the hashtable bcz its a prime number and will have minimum collisions
    //pass the congestion threshold and size of the hash map
    CongestionHashTable congestion(5, 727);
    congestion.readFile("./data/road_network.csv", win); //pass the window pointer to display error message

    TrafficSignal signals(congestion);
    signals.readTrafficSignalFile("./data/traffic_signals.csv", win); //pass the window pointer to display error message

    do{
        int r = 0; int c = 0;
        //clears screen
        erase();
        mvprintw(r,c,"===== Simulation Dashboard =====");

        int line = 0;
        signals.displaySignals(win, line, 100); //display signal status on the right side
        signals.updateCongestion(40); //update the congestion levels of 40 random roads
        signals.updateTime(g); //update the time of all signals
        
        r++;
        mvprintw(r,c,"[0]. Exit");
        r++;
        mvprintw(r,c,"[1]. Display City Traffic Network");
        r++;
        mvprintw(r,c,"[2]. Display Traffic Signal Status");
        r++;
        mvprintw(r,c,"[3]. Display Congestion Status");
        r++;
        mvprintw(r,c,"[4]. Display Blocked Roads");
        r++;
        mvprintw(r,c,"[5]. Handle Emergency Vehicle Routing");
        r++;
        mvprintw(r,c,"[6]. Block Road Due to Accident");
        r++;
        mvprintw(r,c,"[7]. Simulate Vehicle Routing Manually");
        r++;
        mvprintw(r,c,"[8]. Route Vehicles From File");
        r++;

        signals.displayTraffic(win , r, 0); //display the traffic signals status and road congestion on the bottom
        choice = getch() - '0';
        // choice = 5;
        if(choice != 0){
            if(choice == 1){
                //clear screen
                erase();
                //display the graph
                g.display();
                //disable non blocking input
                nodelay(stdscr, FALSE); 
                //wait for user to press a key
                getch();
                //re enable non blocking input
                nodelay(stdscr, TRUE); 
                choice = -1; //reset choice to allow for non blocking input
            }
            else if(choice == 2){
                int line = 0;

                //clear screen
                erase();
                //display the graph
                signals.displaySignals(win, line, 0);
                //disable non blocking input
                nodelay(stdscr, FALSE); 
                //wait for user to press a key
                getch();
                //re enable non blocking input
                nodelay(stdscr, TRUE); 
                choice = -1; //reset choice to allow for non blocking input

            }
            else if(choice == 3){
                //clear screen
                erase();
                //display the congestion
                congestion.displayRoadCongestion(win);
                //disable non blocking input
                nodelay(stdscr, FALSE); 
                //wait for user to press a key
                getch();
                //re enable non blocking input
                nodelay(stdscr, TRUE); 
                choice = -1; //reset choice to allow for non blocking input
            }
            else if(choice == 4){
                //clear screen
                erase();
                //display blocked roads
                g.displayBlockedRoads();
                //disable non blocking input
                nodelay(stdscr, FALSE); 
                //wait for user to press a key
                getch();
                //re enable non blocking input
                nodelay(stdscr, TRUE); 
                choice = -1; //reset choice to allow for non blocking input
            }
             else if(choice == 5){
                //clear screen
                erase();
                //disable non blocking input
                nodelay(stdscr, FALSE); 
                EmergencyQueue em;
                em.loadFromEmergencyCsv("./data/emergency_vehicles.csv");
                em.executeEmergencyVehicles(&g);
                //wait for user to press a key
                getch();
                //re enable non blocking input
                nodelay(stdscr, TRUE); 
                choice = -1; //reset choice to allow for non blocking input
            }
            else if(choice == 6){
                erase();
                nodelay(stdscr,FALSE);
                mvprintw(0,0,"Enter start intersection: ");
                echo();
                refresh();
                char start = getch();
                mvprintw(1,0,"Enter end intersection: ");
                refresh();
                char end = getch();
                noecho();
                nodelay(stdscr,TRUE);
                g.blockRoad(start,end);
                choice = -1;
            }
            else if(choice == 7){
                erase();
                nodelay(stdscr,FALSE);
                mvprintw(0,0,"Enter start point: ");
                echo();
                refresh();
                char start = getch();
                mvprintw(1,0,"Enter End Point: ");
                refresh();
                char end = getch();
                noecho();
                g.vehicleRouting(start,end,27, signals);
                nodelay(stdscr,TRUE);
                choice = -1;
            }
            else if(choice == 8){
                nodelay(stdscr,FALSE);
                g.vehicleRoutingUsingFile("./data/vehicles.csv",signals);
                nodelay(stdscr,TRUE);
                choice = -1;
            }
        }
        refresh();
        napms(1000);

    }while(choice != 0);

    endwin();
    return 0;
}