// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GraphNode.h"
#include <vector>
#include <queue>


/**
 * 
 */
class PSFG_ARTEFACT_API NavGraph
{
	
public:
	NavGraph(int Height, int Width, int Resolution, UWorld* world);
	~NavGraph();

	int MaxHeight;
	int MaxWidth;
	UWorld* World;

	TArray<GraphNode> Nodes; //Stores only valid node objects
	std::vector<int> Grid; //Stores index of nodes

	void GenerateGridNodes(FVector centerlocation, FVector Spacing, int divisions, int offsetx, int offsety, float maxz);
		void AddNode(int X, int Y, FVector& WorldLocation);
		void ConnectNodes(int NodeA, int NodeB);
		bool ProjectNode(FVector startlocation, float maxdistance, float& ZHeight);
		int FindClosestNode(FVector Location);
		int FindNeighbour(int NodeGridIndex, int xoffset, int yoffset);
		int NodeIndexToGridIndex(int NodeIndex);

private:
	float CalculateHCost(int sourcenodeindex, int targetnodeindex); //Calculates the heuristic cost
	void DebugProjectPath(std::vector<int>& Path, int Value);
	
public:
	std::vector<int> FindPathAStar(int source, int target); //Finds path using Grid Indexs
	std::queue<FVector> FindPath(FVector start, FVector end); //Finds Path using A* Search with FVectors


	bool bDebugDisplayNodes = false;
};
