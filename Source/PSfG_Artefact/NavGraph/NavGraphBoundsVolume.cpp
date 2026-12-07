// Fill out your copyright notice in the Description page of Project Settings.


#include "NavGraphBoundsVolume.h"
#include <Queue>

// Sets default values
ANavGraphBoundsVolume::ANavGraphBoundsVolume()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	BoundingBox = CreateDefaultSubobject<UBoxComponent>(TEXT("BoundingBox"));
	SetRootComponent(BoundingBox);
}

void ANavGraphBoundsVolume::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

}

// Called when the game starts or when spawned
void ANavGraphBoundsVolume::BeginPlay()
{
	Super::BeginPlay();


	//Sets TraceLength by scaled extent / Divisions
	const FVector ScaledBoxExtent = BoundingBox->GetScaledBoxExtent() * 2.f;
	TraceLength.X = (ScaledBoxExtent.X) / (TraceDivisions);
	TraceLength.Y = ScaledBoxExtent.Y / TraceDivisions;
	TraceLength.Z = ScaledBoxExtent.Z;


	CoarseGraph = new NavGraph(TraceDivisions, TraceDivisions, 1, GetWorld());
	CoarseGraph->bDebugDisplayNodes = true;

	FVector CenterTop = GetActorLocation();
	CenterTop.Z = TraceLength.Z;

	CoarseGraph->GenerateGridNodes(CenterTop, TraceLength, TraceDivisions, 0, 0, TraceLength.Z);
	FlushPersistentDebugLines(GetWorld());
	DebugDisplayConnections(CoarseGraph, 0, FColor::Blue);

	ChunkedGetPath(FVector(890.000000, -2740.000000,0.000000), FVector(5740.000000, 2480.000000, 0.000000), 5);

}

void ANavGraphBoundsVolume::DebugDisplayConnections(NavGraph* Graph, float Offset, FColor Colour)
{
	for (int i = 0; i < Graph->Grid.size(); i++)
	{
		if (Graph->Grid[i] != INDEX_NONE)
		{
			for (auto Edge : Graph->Nodes[Graph->Grid[i]].AdjacencyList)
			{
				DrawDebugLine(GetWorld(), Graph->Nodes[Edge.From].WorldPos + FVector(0, 0, Offset), Graph->Nodes[Edge.To].WorldPos + FVector(0, 0, Offset), Colour, true);
			}
		}
	}
}

std::queue<FVector> ANavGraphBoundsVolume::ChunkedGetPath(FVector start, FVector end, int resolution)
{
	//FlushPersistentDebugLines(GetWorld());
	int startnode = CoarseGraph->FindClosestNode(start);
	int endnode = CoarseGraph->FindClosestNode(end);

	startnode = CoarseGraph->NodeIndexToGridIndex(startnode);
	endnode = CoarseGraph->NodeIndexToGridIndex(endnode);

	std::vector<int> PathOfNodes = CoarseGraph->FindPathAStar(startnode, endnode); //Generate a coarse path to target

	NavGraph* ChunkedGraph = new NavGraph(TraceDivisions, TraceDivisions, resolution, GetWorld()); //create a new graph for detailed path

	UE_LOG(LogTemp, Warning, TEXT("TraceDivisions = %d"), TraceDivisions);

	for (int i = 0; i < PathOfNodes.size(); i++)
	{
			FVector Location = CoarseGraph->Nodes[PathOfNodes[i]].WorldPos;
			ChunkedGraph->GenerateGridNodes(Location, (TraceLength / (resolution - 1)), resolution, i * resolution, i * resolution, TraceLength.Z);

		//FlushPersistentDebugLines(GetWorld());
		DebugDisplayConnections(ChunkedGraph, 0, FColor::Green);
	}
		for (int w = 0; w < ChunkedGraph->Grid.size(); w++)
		{
			//UE_LOG(LogTemp, Warning, TEXT("Index[%d] : [%d]"),w, ChunkedGraph->Grid[w]);
			if (ChunkedGraph->Grid[w] != INDEX_NONE)
			{
				FVector NodeStart = ChunkedGraph->Nodes[ChunkedGraph->Grid[w]].WorldPos;
				DrawDebugLine(GetWorld(), NodeStart, NodeStart + FVector(0, 0, 100), FColor::Blue, true);
			}
		}
		return ChunkedGraph->FindPath(start, end);
}

// Called every frame
void ANavGraphBoundsVolume::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}


std::queue<FVector> ANavGraphBoundsVolume::GetPath(FVector start, FVector end)
{
	return CoarseGraph->FindPath(start, end);
}

NavGraph* ANavGraphBoundsVolume::GetNavGraph()
{
	return CoarseGraph;
}

FVector ANavGraphBoundsVolume::GetRandomPointInBounds()
{
	FVector Extent = BoundingBox->GetScaledBoxExtent();
	FVector Origin = BoundingBox->GetComponentLocation();

	FBox Bounds(Origin - Extent, Origin + Extent);

	return FMath::RandPointInBox(Bounds);
}


