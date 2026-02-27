#include "AStar.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <windows.h>



AStar::AStar()
{
}

AStar::~AStar()
{
    for (Node* node : openList)
    {
        SafeDelete(node);
    }
    openList.clear();

    for (Node* node : closedList)
    {
        SafeDelete(node);
    }
    closedList.clear();
}

std::vector<Node*> AStar::FindPath(Node* startNode, Node* goalNode, std::vector<std::vector<int>>& grid)
{
    return std::vector<Node*>();
}

void AStar::DisplayGridWithPath(std::vector<std::vector<int>>& grid, const std::vector<Node*>& path)
{
    static COORD position = { 0,0 };
    static HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(handle, position);

    // 색상 값
    static int white = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    static int green = FOREGROUND_GREEN;
    static int red = FOREGROUND_RED;

    // 맵 출력
    for (int y = 0; y < static_cast<int>(grid.size()); ++y)
    {
        for (int x = 0; x < static_cast<int>(grid[0].size()); ++x)
        {
            int& value = grid[y][x];
            // 경로.(+ 였던 것 다시 되돌리는 것임)
            if (value == 5)
            {
                value = 0;
            }
        }
        std::cout << "\n";
    }

    // 맵 출력
    for (int y = 0; y < static_cast<int>(grid.size()); ++y)
    {
        for (int x = 0; x < static_cast<int>(grid[0].size()); ++x)
        {
            //시작 위치 = 2.
            if (grid[y][x] == 2)
            {
                SetConsoleTextAttribute(handle, red);
                std::cout << "S ";
            }

            // 목표 위치 = 2.
            if (grid[y][x] == 3)
            {
                SetConsoleTextAttribute(handle, red);
                std::cout << "G ";
                continue;
            }


            // 장애물 = 1.
            if (grid[y][x] == 1)
            {
                SetConsoleTextAttribute(handle, green);
                std::cout << "1 ";
                continue;
            }

            // 빈 공간 = 0.
            if (grid[y][x] == 0)
            {
                SetConsoleTextAttribute(handle, white);
                std::cout << "0 ";
            }
        }
        std::cout << "\n";
    }

    // 경로 출력.
    for (Node* const node : path)
    {
        position.X = static_cast<short>(node->position.x * 2);
        position.Y = static_cast<short>(node->position.y);

        SetConsoleCursorPosition(handle, position);
        SetConsoleTextAttribute(handle, green);

        std::cout << "* ";

        // delay
        DWORD delay = static_cast<DWORD>(0.05f * 1000);
        Sleep(delay);
    }
}

std::vector<Node*> AStar::ConstructPath(Node* goalNode)
{
    std::vector<Node*> path;

    Node* currentNode = goalNode;
    while (currentNode)
    {
        path.emplace_back(currentNode);
        currentNode = currentNode->parentNode;
    }

    // 위 결과는 순서가 거꾸로.
    // 따라서, 다시 정렬 필요.
    std::reverse(path.begin(), path.end());

    return path;
}

float AStar::CalculateHeuristic(Node* currentNode, Node* goalNode)
{
    // 추정 비용 계산 함수.
    // 고민 해 볼 계산 방식.
    // 현재노드에서 목표 노드까지의 비용 계산.
    // 단순 거리를 휴리스틱 비용으로 계산.
    // 면접 에이스타 최적화해보셨냐, 휴리스틱 어떤 방식썼냐 왜 그거 썼냐 다른 방식은 왜 떄문에 안썼냐
    // sqrt가 비쌈, 이 함수는 매 틱 불리우기 때문에 sqrt 최적화 하면좋음
    Position diff = *currentNode - *goalNode;
    return (float)std::sqrt(diff.x * diff.x + diff.y * diff.y);
}

bool AStar::IsInRange(int x, int y, const std::vector<std::vector<int>>& grid)
{
    if (grid.empty() || grid[0].empty())
    {
        return false;
    }

    // x,y 범위가 벗어났는지 확인.
    if (x < 0 || x >= static_cast<int>(grid[0].size())
        || y < 0 || y >= static_cast<int>(grid.size()))
    {
        return false;
    }
    return true;
}

bool AStar::HasVisited(int x, int y, float gCost)
{
    for (Node* const node : openList)
    {
        if (node->position.x == x && node->position.y && gCost >= node->gCost)
            return true;
    }

    for (Node* const node : closedList)
    {
        if (node->position.x == x && node->position.y && gCost >= node->gCost)
            return true;
    }
    return false;
}

bool AStar::IsDestination(const Node* node)
{
    return *node == *goalNode;
}

void AStar::Print(const std::vector<std::vector<int>>& grid)
{
    static COORD position = { };
    static HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(handle, position);

    // 색상 값
    static int white = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    static int green = FOREGROUND_GREEN;
    static int red = FOREGROUND_RED;

    // 맵 출력
    for (int y = 0; y < static_cast<int>(grid.size()); ++y)
    {
        for (int x = 0; x < static_cast<int>(grid[0].size()); ++x)
        {
            //시작 위치 = 2.
            if (grid[y][x] == 2)
            {
                SetConsoleTextAttribute(handle, red);
                std::cout << "S ";
            }

            // 목표 위치 = 2.
            if (grid[y][x] == 3)
            {
                SetConsoleTextAttribute(handle, red);
                std::cout << "G ";
                continue;
            }

            // 장애물 = 1.
            if (grid[y][x] == 1)
            {
                SetConsoleTextAttribute(handle, white);
                std::cout << "1 ";
                continue;
            }

            // 경로 = 5.
            if (grid[y][x] == 5)
            {
                SetConsoleTextAttribute(handle, green);
                std::cout << "+ ";
                continue;
            }

            // 빈 공간 = 0.
            if (grid[y][x] == 0)
            {
                SetConsoleTextAttribute(handle, white);
                std::cout << "0 ";
                continue;
            }
        }
        std::cout << "\n";
    }

    //위치 초기화
    position.X = 0;
    position.Y = 0;
}
