// Fill out your copyright notice in the Description page of Project Settings.


#include "GraphEdge.h"

GraphEdge::GraphEdge(int to, int from)
{
	To = to;
	From = from;
}

float GraphEdge::CalculateCost(FVector A, FVector B)
{
	return FVector::Dist(A, B);
}
