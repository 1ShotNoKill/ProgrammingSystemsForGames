// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GraphNode.h"
#include <vector>


/**
 * 
 */
class PSFG_ARTEFACT_API NavGraph
{
	
public:
	NavGraph(int Height, int Width);
	~NavGraph();

	int MaxHeight;
	int MaxWidth;


	TArray<GraphNode> Nodes;
	std::vector<int> Grid;


	void AddNode(int X, int Y, FVector& WorldLocation);
	void ConnectNodes(int NodeA, int NodeB);

	std::vector<int> FindPathDFS(int StartPos, int EndPos,UWorld* DebugWorld);
	std::vector<int> FindPathAStar(int source, int target, UWorld* DebugWorld);
};
