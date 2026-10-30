// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include <vector>
#include "GraphEdge.h"

/**
 * 
 */
class PSFG_ARTEFACT_API GraphNode
{
public:
	std::vector<GraphEdge> AdjacencyList;
	FVector WorldPos;
	
};
