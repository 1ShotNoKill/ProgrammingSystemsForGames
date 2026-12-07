// Fill out your copyright notice in the Description page of Project Settings.


#include "NavGraph.h"
#include <stack>

NavGraph::NavGraph(int Height, int Width,int Resolution, UWorld* world) : MaxHeight(Height*Resolution), MaxWidth(Width* Resolution), Grid((Width* Resolution)*(Height* Resolution),INDEX_NONE) //Constructor with member initiliser list | Index none = -1
{
	World = world;
}

NavGraph::~NavGraph()
{
}

bool NavGraph::ProjectNode(FVector startlocation, float maxdistance, float& ZHeight) //Projects the node location downwards until it hits an object or reaches maxdistance
{
	FHitResult Result;
	FVector EndLocation = startlocation;
	EndLocation.Z = EndLocation.Z - maxdistance;
	World->LineTraceSingleByChannel(Result, startlocation, EndLocation, ECC_Visibility);
	if (Result.bBlockingHit)
	{
		ZHeight = Result.Location.Z;
#if WITH_EDITOR 
		if(bDebugDisplayNodes)DrawDebugLine(World, Result.Location + FVector(0, 0, 50), Result.Location, FColor::Blue, true);
#endif
	}
	return Result.bBlockingHit;
	//if (Result.bBlockingHit) return Result.Location;

}

void NavGraph::AddNode(int X, int Y, FVector& WorldLocation) //Creates new node and connects neighbours (left, Down, LeftDiag,RightDiag)
{
	GraphNode Node;
	Node.WorldPos = WorldLocation; //Associate world position to node
	
	const int GridIndex = Y * MaxWidth + X; //uses the x and y to find gridindex

	if (Grid[GridIndex] != INDEX_NONE)
	{
		//UE_LOG(LogTemp, Warning, TEXT("Found node at index, %d"),Grid[GridIndex]);
		return;
	}
	const int NodeIndex = Nodes.Add(Node);
	Grid[GridIndex] = NodeIndex; //changes grid element from -1 to the valid index of the node

	int NeighbourIndex;

		//Issue: Did not check if x went below 0 resulting in left most nodes connecting to the right most nodes a column below
		NeighbourIndex = FindNeighbour(GridIndex, -1, 0);
		if (NeighbourIndex != INDEX_NONE)
		{
			//UE_LOG(LogTemp, Warning, TEXT("NeighbourIndex = %d"), NeighbourIndex);
			ConnectNodes(NodeIndex, NeighbourIndex);
			//UE_LOG(LogTemp, Warning, TEXT("[%d] Left Neighbour is %d"), NodeIndex, NeighbourIndex);
		}	

		NeighbourIndex = FindNeighbour(GridIndex, 0, -1);
		if (NeighbourIndex != INDEX_NONE)
		{
			ConnectNodes(NodeIndex, NeighbourIndex); 
			//UE_LOG(LogTemp, Warning, TEXT("[%d] Bottom Neighbour is %d"), NodeIndex, NeighbourIndex);
		}
		NeighbourIndex = FindNeighbour(GridIndex, -1, -1);
		if (NeighbourIndex != INDEX_NONE)
		{
			ConnectNodes(NodeIndex, NeighbourIndex);
			//UE_LOG(LogTemp, Warning, TEXT("[%d] Left Diagonal Neighbour is %d"), NodeIndex, NeighbourIndex);
		}
		NeighbourIndex = FindNeighbour(GridIndex, 1, -1);
		if (NeighbourIndex != INDEX_NONE)
		{
			ConnectNodes(NodeIndex, NeighbourIndex);
			//UE_LOG(LogTemp, Warning, TEXT("[%d] Right Diagonal Neighbour is %d"), NodeIndex, NeighbourIndex);
		}
}

void NavGraph::ConnectNodes(int NodeA, int NodeB) //Connects nodes Bi-Directionally
{
	if (!Nodes.IsValidIndex(NodeA) || !Nodes.IsValidIndex(NodeB)) return;
	if (NodeA == NodeB) return;
	FHitResult Result;
	FVector Start = Nodes[NodeA].WorldPos;
	FVector End = Nodes[NodeB].WorldPos;
	World->LineTraceSingleByChannel(Result, Start, End, ECC_Visibility);
	//if(!Result.bBlockingHit)DrawDebugLine(World, Start, End,FColor::Green, true);

	//else DrawDebugLine(World, Start, End,FColor::Red, true);
	
	
	
	if (!Result.bBlockingHit)
	{
		
		Nodes[NodeB].AdjacencyList.push_back(GraphEdge(NodeA, NodeB)); //Connects Node B to A
		Nodes[NodeA].AdjacencyList.push_back(GraphEdge(NodeB, NodeA)); //Connects Node A to B
		//UE_LOG(LogTemp, Warning, TEXT("%d is connected to %d"), NodeA, NodeB);
	}
}

void NavGraph::GenerateGridNodes(FVector centerlocation, FVector Spacing, int divisions, int offsetx, int offsety, float maxz)
{
	if (divisions <= 0) return; //returns to avoid divide by zero and negative numbers

	float HalfDivision = (divisions-1) / 2.f;

	for (int WorldX = 0; WorldX < divisions; WorldX++)
	{
		for (int WorldY = 0; WorldY < divisions; WorldY++)
		{
			FVector NodeLocation = centerlocation + FVector((WorldX - HalfDivision) * Spacing.X, (WorldY - HalfDivision) * Spacing.Y, 0);

			float Z;
			if (ProjectNode(NodeLocation, maxz, Z))
			{
				NodeLocation.Z = Z;
				AddNode(WorldY + offsety, WorldX + offsetx, NodeLocation);
			}
		}
	}
}

float NavGraph::CalculateHCost(int sourcenodeindex, int targetnodeindex)
{
	FVector StartDeltaPos = Nodes[sourcenodeindex].WorldPos - Nodes[targetnodeindex].WorldPos; //Gets DeltaPosition from current node to target
	float HCost = FMath::Abs(StartDeltaPos.X) + FMath::Abs(StartDeltaPos.Y) + FMath::Abs(StartDeltaPos.Z); // Calculates the Manhatten Distance
	return HCost;
}

void NavGraph::DebugProjectPath(std::vector<int> &Path, int Value)
{
	if (World && Path.size() > 0) //Debug Visualization of path
	{
		UE_LOG(LogTemp, Warning, TEXT("Nodes Checked = %d"), Value);
		for (int i = 0; i < Path.size(); i++)
		{
			//UE_LOG(LogTemp, Warning, TEXT("%d"), Path[i]);
			GraphNode start = Nodes[Path[i]];

			if (i + 1 < Path.size())
			{
				GraphNode end = Nodes[Path[i + 1]];
				DrawDebugLine(World, start.WorldPos + FVector(0, 0, 100), end.WorldPos + FVector(0, 0, 100), FColor::Red, true);
			}
		}
	}
}

int NavGraph::FindClosestNode(FVector Location) //returns node index
{
	
	float ClosestDistance = MAX_FLT;
	int ClosestNode = INDEX_NONE;

	if (Nodes.Num() <= 0) return INDEX_NONE;	

	for (int i = 0; i < Nodes.Num(); i++)
	{
		if (!Nodes.IsValidIndex(i)) continue;
		float NodeDistance = FVector::Dist(Location, Nodes[i].WorldPos);
		
		if (NodeDistance < ClosestDistance)
		{
			ClosestDistance = NodeDistance;
			ClosestNode = i;
		}
	}
	return ClosestNode;
}

int NavGraph::FindNeighbour(int NodeGridIndex, int xoffset, int yoffset) //Uses a nodes grid index to get the neighbouring node index
{
	if (Grid[NodeGridIndex] == -1) return INDEX_NONE;
	
	int X = NodeGridIndex % MaxWidth;
	int Y = NodeGridIndex / MaxWidth;

	int NeighbourGridX = X + xoffset;
	int NeightbourGridY = Y + yoffset;


	int NeighbourGridIndex = (Y + yoffset) * MaxWidth + (X + xoffset);

	if (NeighbourGridX < 0 || NeighbourGridX >= MaxHeight || NeightbourGridY < 0 || NeightbourGridY >= MaxWidth)
	{
		return INDEX_NONE;
	}	
	return Grid[NeighbourGridIndex];

}

int NavGraph::NodeIndexToGridIndex(int NodeIndex)
{
	for (int i = 0; i < Grid.size(); i++)
	{
		if (Grid[i] == NodeIndex) return i;
	}
	return INDEX_NONE;
}

std::vector<int> NavGraph::FindPathAStar(int source, int target) //uses NodeGridIndex as input and outputs node index
{
	int SourceNodeIndex = Grid[source];
	int TargetNodeIndex = Grid[target];

	if (!Nodes.IsValidIndex(SourceNodeIndex) || !Nodes.IsValidIndex(TargetNodeIndex)) //Checks if there is a valid node at source and target using grid for index lookup
	{
		UE_LOG(LogTemp, Warning, TEXT("Path not defined"));
		return {};
	}
	
	std::vector<int> Route(Nodes.Num(),-1); //Defines Route vector with maxsize of total nodes and sets all values to -1
	std::vector<float> Cost(Nodes.Num(),MAX_FLT); //Defines Cost vector with maxsize of total nodes and sets all values to maxfloat

	std::priority_queue<std::pair<float, int>, //Defines entries
					    std::vector<std::pair<float,int>>, //Defines a container for the entires
		                std::greater<std::pair<float,int>>>PQueue; //Defines the order in which the containers are organised. Default queue is Max-Heap but for a* Min-Heap is needed

	Cost[SourceNodeIndex] = 0; //sets first index of costs to 0
	float HCost = CalculateHCost(SourceNodeIndex, TargetNodeIndex);
	PQueue.push({ HCost,SourceNodeIndex}); //Adds cost and source index to queue
	int Value = 0;
	
	while (!PQueue.empty()) //loops through all queued elements
	{
		Value++;
		auto [CurrentCost, CurrentNode] = PQueue.top(); PQueue.pop(); //remove the topmost element

		if (CurrentNode == TargetNodeIndex) break; //Check if the current node is the target
		
		for (GraphEdge Edge : Nodes[CurrentNode].AdjacencyList) //loop through all edges
		{
			float NewCost = Cost[CurrentNode] + Edge.CalculateCost(Nodes[CurrentNode].WorldPos,Nodes[Edge.To].WorldPos); //calculate new cost (G-Cost)
			if (NewCost < Cost[Edge.To]) //Compare the element in cost list to the new and update if cheaper
			{
				FVector DeltaPos = Nodes[Edge.To].WorldPos - Nodes[TargetNodeIndex].WorldPos; //Gets DeltaPosition from current node to target
				float HeuristicCost = FMath::Abs(DeltaPos.X) + FMath::Abs(DeltaPos.Y) + FMath::Abs(DeltaPos.Z); // Calculates the Manhatten Distance (HCost)

				Cost[Edge.To] = NewCost; 
				Route[Edge.To] = CurrentNode;
				PQueue.push({ NewCost + HeuristicCost,Edge.To });
			}
		}
	}

	if (Cost[TargetNodeIndex] == FLT_MAX)
	{
		UE_LOG(LogTemp, Warning, TEXT("No Path"));
			return{}; //check if target node equals max float, means no route to target
	}


	/* Path Data ---------------------*/
	std::vector<int> Path;
	int CurrentNode = TargetNodeIndex;
	while (CurrentNode != -1)
	{
		Path.push_back(CurrentNode);
		if (CurrentNode == SourceNodeIndex) break;
		CurrentNode = Route[CurrentNode];
	}

	if (Path.back() != SourceNodeIndex) return{}; //check if source node is within the path, if not then no route to source
	std::reverse(Path.begin(), Path.end()); //if path is valid then reverse path list
	/*--------------------------------*/
	//FlushPersistentDebugLines(World);
	DebugProjectPath(Path, Value);
	return Path;
}

std::queue<FVector> NavGraph::FindPath(FVector start, FVector end)
{
	int StartIndex = FindClosestNode(start);
	int EndIndex = FindClosestNode(end);

	if(StartIndex == INDEX_NONE || EndIndex == INDEX_NONE)	return std::queue<FVector>();

	std::vector<int> IndexPath = FindPathAStar(StartIndex, EndIndex);


	std::queue<FVector> LocationPath;

	for (int i = 0; i < IndexPath.size(); i++)
	{
		LocationPath.push(Nodes[IndexPath[i]].WorldPos);
	}
	return LocationPath;
}







