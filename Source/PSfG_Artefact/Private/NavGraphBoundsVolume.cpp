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

// Called when the game starts or when spawned
void ANavGraphBoundsVolume::BeginPlay()
{
	Super::BeginPlay();

	//Sets TraceLength by scaled extent / Divisions
	TraceLength.X = (BoundingBox->GetScaledBoxExtent().X * 2) / TraceDivisions;
	TraceLength.Y = (BoundingBox->GetScaledBoxExtent().Y * 2) / TraceDivisions;
	TraceLength.Z = BoundingBox->GetScaledBoxExtent().Z * 2;	

	NavGraph LocalGraph(TraceDivisions, TraceDivisions);
	CoarseGraph = &LocalGraph;
	GenerateGraph(*CoarseGraph);


	/*UE_LOG(LogTemp, Warning, TEXT("DFS Start..."));
	std::vector<int> path = CoarseGraph->FindPathDFS(StartNode, EndNode,ShowPath ? GetWorld() : nullptr);
	UE_LOG(LogTemp, Warning, TEXT("DFS Returned %d nodes"), (int)path.size());*/

	std::vector<int> Path = CoarseGraph->FindPathAStar(StartNode, EndNode, GetWorld());
}

void ANavGraphBoundsVolume::GenerateGraph(NavGraph& Graph)
{
	FVector OutLocation;
	/*Trace Settings----------------*/
	// Defines where tracing should start (Top Left of bounding box)
	FVector Start = GetActorLocation() - BoundingBox->GetScaledBoxExtent();
	Start.Z = GetActorLocation().Z + BoundingBox->GetScaledBoxExtent().Z;

	//Defines where the traces should end
	FVector End = Start;
	End.X = End.X + TraceLength.X;
	/*----------------------------------*/
	//Loops through all division locations and traces to ground for suitable node locations
	for (int Y = 0; Y < TraceDivisions; Y++) //Vertical Loop
	{
		//FVector VStart = Start + FVector(Y*TraceLength.X,0,0);
		//FVector VEnd = End + FVector(Y * TraceLength.X,0,0);
			//if (TraceToGround(VStart, VStart - FVector(0, 0, TraceLength.Z), OutLocation)) NodeLocations.push(OutLocation);
		for (int X = 0; X < TraceDivisions; X++) //Horizontal Loop
		{
			FVector HStart = Start + FVector(Y * TraceLength.X, X * TraceLength.Y, 0);
			FVector HEnd = Start + FVector(Y * TraceLength.X, TraceLength.Y + X * TraceLength.Y, 0);
			if (TraceToGround(HStart, HStart - FVector(0, 0, TraceLength.Z), OutLocation)) CoarseGraph->AddNode(X,Y,OutLocation);



			//Graph.AddNode(Y, X, OutLocation);
		}
	}
//#if WITH_EDITOR
//	UE_LOG(LogTemp,Warning,TEXT("Num of Nodes = %d"), CoarseGraph->Nodes.Num());
//	UE_LOG(LogTemp, Warning, TEXT("Grid:"));
//	for (auto Index : CoarseGraph->Grid)
//	{
//		UE_LOG(LogTemp, Warning, TEXT("%d"), Index);
//	}
//#endif
}

bool ANavGraphBoundsVolume::TraceToGround(FVector Start, FVector End, FVector& HitResult)
{
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	FHitResult Result;
	GetWorld()->LineTraceSingleByChannel(Result, Start, End, TraceChannel, QueryParams);
	
	if (Result.bBlockingHit)
	{
		HitResult = Result.Location;
#if WITH_EDITOR 
		if(Shownodes == true) DrawDebugLine(GetWorld(), Result.Location + FVector(0,0,50), Result.Location, FColor::Blue, true);
#endif
	}
	return Result.bBlockingHit;
}

// Called every frame
void ANavGraphBoundsVolume::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}