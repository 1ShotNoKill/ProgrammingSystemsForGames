// Fill out your copyright notice in the Description page of Project Settings.


#include "NavGraph.h"
#include <stack>
#include <queue>

NavGraph::NavGraph(int Height, int Width) : MaxHeight(Height), MaxWidth(Width), Grid(Width*Height,INDEX_NONE) //Constructor with member initiliser list | Index none = -1
{
	//MaxHeight = Height;
	//MaxWidth = Width;
	//Grid.assign(Width * Height, -1);
	Grid.reserve(Height * Width);
}

NavGraph::~NavGraph()
{
}

void NavGraph::AddNode(int X, int Y, FVector& WorldLocation) //Creates new node and connects neighbours (left & Bottom only)
{
	GraphNode Node;
	Node.WorldPos = WorldLocation; //Associate world position to node
	const int NodeIndex = Nodes.Add(Node);
	const int GridIndex = Y * MaxWidth + X; //uses the x and y to find
	
	Grid[GridIndex] = NodeIndex; //changes grid element from -1 to the valid index of the node

	int LeftNeighbourGridIndex = Y * MaxWidth + (X - 1); //Uses grid search formula to find the left neighbouring node
	int BottomNeighbourGridIndex = (Y - 1) * MaxWidth + X; //similar to above just down
	int NeighbourIndex;

	if (LeftNeighbourGridIndex >= 0 && X>0) // Finds the neighbouring node to the left of the newly created node, if within bounds
	{
		//Issue: Did not check if x went below 0 resulting in left most nodes connecting to the right most nodes a column below
		NeighbourIndex = Grid[LeftNeighbourGridIndex];
		
		
		if (NeighbourIndex != INDEX_NONE)
		{
			ConnectNodes(NodeIndex, NeighbourIndex);
			UE_LOG(LogTemp, Warning, TEXT("[%d] Left Neighbour is %d"), NodeIndex, NeighbourIndex);
		}	
	}
	if (BottomNeighbourGridIndex >= 0 && Y>0) //Finds the neighbouring node below the newly created node, if within bounds
	{
		NeighbourIndex = Grid[BottomNeighbourGridIndex];
		if (NeighbourIndex != INDEX_NONE)
		{
			ConnectNodes(NodeIndex, NeighbourIndex); 
			UE_LOG(LogTemp, Warning, TEXT("[%d] Bottom Neighbour is %d"), NodeIndex, NeighbourIndex);
		}
			

	}

}

void NavGraph::ConnectNodes(int NodeA, int NodeB) //Connects nodes Bi-Directionally
{
	Nodes[NodeB].AdjacencyList.push_back(GraphEdge(NodeA, NodeB)); //Connects Node B to A
	Nodes[NodeA].AdjacencyList.push_back(GraphEdge(NodeB, NodeA)); //Connects Node A to B
}

std::vector<int> NavGraph::FindPathDFS(int StartPos, int EndPos, UWorld* DebugWorld)
{
	std::vector<int> Route(Nodes.Num(), -1);
	std::vector<bool> Visited(Nodes.Num(), false);
	std::stack<GraphEdge> Stack;

	Visited[StartPos] = true;

	for (auto edge : Nodes[StartPos].AdjacencyList)
	{
		int Neighbour = edge.To;

		if (!Visited[Neighbour])
		{
			Visited[Neighbour] = true;
			Route[Neighbour] = StartPos;
			Stack.push(edge);
		}
	}
	

	while (!Stack.empty()) //while items in stack
	{
		GraphEdge LocalEdge = Stack.top(); //get top edge
		Stack.pop();

		int currentnode = LocalEdge.To;

		if (currentnode == EndPos) break;

		for (auto edge : Nodes[currentnode].AdjacencyList)
		{
			int neighbour = edge.To;

			if (!Visited[neighbour])
			{
				Visited[neighbour] = true;
				Route[neighbour] = currentnode;
				Stack.push(edge);
			}
		}
	}
	if (!Visited[EndPos])
	{
		return {};
	}

	std::vector<int> Path;
	int CurrentNode = EndPos;
	while (CurrentNode != -1)
	{
		Path.push_back(CurrentNode);
		if (CurrentNode == StartPos) break;
		CurrentNode = Route[CurrentNode];
	}

	if (Path.back() != StartPos) return{};

	std::reverse(Path.begin(), Path.end());

	
	if (DebugWorld && Path.size() > 0)
	{	
		for (int i = 0; i < Path.size(); i++)
		{
			UE_LOG(LogTemp, Warning, TEXT("%d"), Path[i]);

			GraphNode start = Nodes[Path[i]];

			if (i + 1 < Path.size())
			{
				GraphNode end = Nodes[Path[i + 1]];
				DrawDebugLine(DebugWorld, start.WorldPos, end.WorldPos, FColor::Red, true);
			}
		}
	}
	return Path;

}

std::vector<int> NavGraph::FindPathAStar(int source, int target, UWorld* DebugWorld)
{
	if (!Nodes.IsValidIndex(Grid[source]) || !Nodes.IsValidIndex(Grid[target]))
	{
		UE_LOG(LogTemp, Warning, TEXT("Path not defined"));
		return {};
	}
	
	std::vector<int> Route(Nodes.Num(),-1);
	std::vector<float> Cost(Nodes.Num(),MAX_FLT);
	std::priority_queue<std::pair<float, int>, //Defines entries
					    std::vector<std::pair<float,int>>, //Defines a container for the entires
		                std::greater<std::pair<float,int>>>PQueue; //Defines the order in which the containers are organised. Default queue is Max-Heap but for a* Min-Heap is needed

	Cost[source] = 0.f;
	PQueue.push({ 0.f,source });

	while (!PQueue.empty()) //loops through all queued elements
	{
		auto [CurrentCost, CurrentNode] = PQueue.top(); PQueue.pop(); //remove the topmost element
		if (CurrentNode == target) break;
		if (CurrentCost > Cost[CurrentNode]) continue; //check if there outdated costs and skip them

		for (GraphEdge Edge : Nodes[CurrentNode].AdjacencyList) //loop through all edges
		{
			float NewCost = CurrentCost + Edge.CalculateCost(Nodes[CurrentNode].WorldPos,Nodes[Edge.To].WorldPos); //calculate new cost
			if (NewCost < Cost[Edge.To])
			{
				Cost[Edge.To] = NewCost; //Compare the element in cost list to the new and update if cheaper
				Route[Edge.To] = CurrentNode;
				PQueue.push({ NewCost,Edge.To });
			}
		}
	}

	if (Cost[Grid[target]] == FLT_MAX) return{}; //check if target node equals max float, means no route to target

	std::vector<int> Path;
	int CurrentNode = Grid[target];
	while (CurrentNode != -1)
	{
		Path.push_back(CurrentNode);
		if (CurrentNode == source) break;
		CurrentNode = Route[CurrentNode];
	}

	if (Path.back() != source) return{}; //check if source node is within the path, if not then no route to source
	std::reverse(Path.begin(), Path.end()); //if path is valid then reverse path list
	
	if (DebugWorld && Path.size() > 0)
	{
		for (int i = 0; i < Path.size(); i++)
		{
			UE_LOG(LogTemp, Warning, TEXT("%d"), Path[i]);

			GraphNode start = Nodes[Path[i]];

			if (i + 1 < Path.size())
			{
				GraphNode end = Nodes[Path[i + 1]];
				DrawDebugLine(DebugWorld, start.WorldPos+FVector(0,0,50), end.WorldPos+ FVector(0, 0, 50), FColor::Red, true);
			}
		}
	}
	
	return Path;
}





