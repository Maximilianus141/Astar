#include <cfloat>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ostream>
#include <string>
#include <thread>
#include <vector>

float calc_heuristic(int pos1X, int pos1Y, int post2X, int post2Y) {
    return sqrt(((pos1X - post2X) * (pos1X - post2X)) + ((pos1Y - post2Y) * (pos1Y - post2Y)));
}

struct position {
public:
    bool obstructed = false;
    int x, y;

    position(int x, int y, bool obstructed) {
        this->x = x;
        this->y = y;
        this->obstructed = obstructed;
    }
};


std::vector<std::vector<char>> map;

char getGridItem(int x, int y) {
    if (x > map[0].size() | x < 0 | y > map.size() - 1 | y < 0){
        return 'W';
    }
    return map[y][x];
}

void putGridItem(char i, int x, int y){
  map[y][x] = i;
}

position getCharInGrid(char c){
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[0].size(); j++) {
            if (map[i][j] == c){
                return position(j, i, false);
            }
        }
    }
    return position(0,0,true);
    
}

std::vector<position> checkNeighbours(int x, int y) {
    std::vector<position> p;
    if ((getGridItem(x + 1,y) == '0' || getGridItem(x + 1,y) == 'O'|| getGridItem(x + 1,y) == 'Z')) {
        p.emplace_back(x + 1, y, false);
    }
    if ((getGridItem(x,y + 1) == '0' || getGridItem(x,y + 1) == 'O'|| getGridItem(x,y + 1) == 'Z')) {
        p.emplace_back(x, y + 1, false);
    }
    if ((getGridItem(x - 1,y) == '0' || getGridItem(x - 1, y) == 'O' || getGridItem(x - 1, y) == 'Z')) {
        p.emplace_back(x - 1, y, false);
    }
    if ((getGridItem(x,y -1) == '0' || getGridItem(x,y - 1) == 'O' || getGridItem(x,y - 1) == 'Z')) {
        p.emplace_back(x, y - 1, false);
    }
    return p;
}


struct Node {
    unsigned int x, y;
    float g = FLT_MAX, h = 0;

public:
    Node *parent = nullptr;

    Node(int x, int y, float g, float h) {
        this->x = x;
        this->y = y;
        this->g = g;
        this->h = h;
    }

    position getPos() {
        return position(x, y, false);
    }

    int getX() const {
        return x;
    }

    int getY() const {
        return y;
    }

    float getG() const {
        return g;
    }

    float getH() const {
        return h;
    }

    float getF() {
        return g + h;
    }

    Node getParent() {
        return *parent;
    }
};


void display() {
    //std::this_thread::sleep_for(std::chrono::milliseconds(15));
    std::cout<< u8"\033[2J\033[1;1H";
    
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[0].size(); j++) {
            if (j == 0 && i != 0) {
                std::cout << std::endl;
            }
            switch (map[i][j]) {
                case 'S':
                    std::cout << "\033[102m" << "  " << "\033[0m";
                    break;
                case 'Z':
                    std::cout << "\033[40m" << "  " << "\033[0m";
                    break;
                case 'W':
                    std::cout << "\033[41m" << "  " << "\033[0m";
                    break;
                case 'X':
                    std::cout << "\033[45m" << "  " << "\033[0m";
                    break;
                case 'O':
                    std::cout << "\033[46m" << "  " << "\033[0m";
                    break;
                case 'P':
                    std::cout << "\033[42m" << "  " << "\033[0m";
                break;
                default: std::cout << "\033[47m" << "  " << "\033[0m";
            }
        }
    }
    std::cout << std::endl;
}


int getLowestF(const std::vector<Node*> &nodes) {
    float lowestF = MAXFLOAT;
    int llowest = 0;
    for (int i = 0; i < nodes.size(); i++) {
        if (nodes[i]->getF() <= lowestF) {
            lowestF = nodes[i]->getF();
            llowest = i;
        }
    }
    return llowest;
}

int checkIfInsideVec(position pos,const std::vector<Node*> &nodes) {
    for (int i = 0; i < nodes.size(); i++) {
        if (nodes.at(i)->getX() == pos.x && nodes.at(i)->getY() == pos.y) {
            return i;
        }
    }
    return -1;
}

void drawVack(Node node) {
    std::vector<Node> nodes;
    nodes.emplace_back(node);
    while (true) {
        if (nodes.back().parent == nullptr) {
            break;
        }
        nodes.emplace_back(nodes.back().getParent());
    }
    for (const Node & node1 : nodes) {
        putGridItem('P', node1.getX(), node1.getY());
    }
    display();
}


void calc(int pos1X, int pos1Y, int pos2X, int pos2Y) {
    Node* start = new Node(pos1X, pos1Y, 0, calc_heuristic(pos1X, pos1Y, pos2X, pos2Y));
    Node* end = new Node(pos2X, pos2Y, MAXFLOAT, 0);
    std::vector<Node*> openNodes = {start};
    std::vector<Node*> closedNodes;
    float nG;
    int posIdx;

    while (!openNodes.empty()) {
        int idx = getLowestF(openNodes);
        Node* current = openNodes[idx];
        openNodes.erase(openNodes.begin() + getLowestF(openNodes));

        if (current->getX() == end->getX() && current->getY() == end->getY()) {
            return drawVack(*current);
        }
        putGridItem('X',current->getX(), current->getY());

        //display();
        closedNodes.push_back(current);
        for (position pos: checkNeighbours(current->getX(), current->getY())) {
            if (checkIfInsideVec(pos, closedNodes) != -1) {
                continue;
            }
            nG = current->getG() + calc_heuristic(current->x, current->y, pos.x, pos.y);

            posIdx = checkIfInsideVec(pos, openNodes);
            if (posIdx == -1) {
                Node* Neighbour = new Node(pos.x, pos.y, nG, calc_heuristic(pos.x, pos.y, end->getX(), end->getY()));
                Neighbour->parent = current;
                openNodes.push_back(Neighbour);
            } else if (nG < openNodes.at(posIdx)->getG()) {
                openNodes.at(posIdx) = new Node(pos.x, pos.y, nG, calc_heuristic(pos.x, pos.y, end->getX(), end->getY()));
                openNodes.at(posIdx)->parent = current;

            }
        }
        putGridItem('O', current->getX(), current->getY());
    }
}
void importGrid(const std::string& s){
    size_t i = 0;
    map.emplace_back();
    for (char c : s){
        if (c == '\n'){
            i++;
            map.emplace_back();
            continue;
        }
        map[i].push_back(c);
    }
    map.pop_back();
}


int main() {
    std::string s((std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>());
    importGrid(s);
    display();
    position start = getCharInGrid('S');
    position end = getCharInGrid('Z');
    std::ifstream tty("/dev/tty");
    tty.get();
    calc(start.x, start.y, end.x, end.y);
    return 0;
}
