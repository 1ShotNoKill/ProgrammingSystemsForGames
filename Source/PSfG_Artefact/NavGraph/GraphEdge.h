// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

/**
 * 
 */
class PSFG_ARTEFACT_API GraphEdge
{
public:
	GraphEdge(int to, int from);
	int To;
	int From;
	float CalculateCost(FVector A, FVector B);
};
