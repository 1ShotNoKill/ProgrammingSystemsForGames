// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimalMovementComponent.h"
#include <Kismet/GameplayStatics.h>


// Sets default values for this component's properties
UAnimalMovementComponent::UAnimalMovementComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAnimalMovementComponent::BeginPlay()
{
	Super::BeginPlay();
}

ANavGraphBoundsVolume* UAnimalMovementComponent::GetNavGraph()
{
	ANavGraphBoundsVolume* NavGraph = Cast<ANavGraphBoundsVolume>(UGameplayStatics::GetActorOfClass(GetWorld(), ANavGraphBoundsVolume::StaticClass()));
	return NavGraph;
}

bool UAnimalMovementComponent::MoveToDesired(FVector end)
{
	FVector start = GetOwner()->GetActorLocation();
	ANavGraphBoundsVolume* NavGraph = GetNavGraph();
	if (!NavGraph) return false;
	WayPoints = NavGraph->GetPath(start, end);
	if (WayPoints.size() <= 0) return false;
	std::queue<FVector> queue = WayPoints;
	for (int i = 0; i < queue.size(); i++)
	{
		FVector Location = queue.front();
		UE_LOG(LogTemp, Warning, TEXT("WAyPoints = X[%f],Y[%f],Z[%f]"), Location.X, Location.Y, Location.Z);
		queue.pop();
	}
	TargetLocation = WayPoints.back();
	return true;
}

void UAnimalMovementComponent::MoveToRandom()
{
	ANavGraphBoundsVolume* NavGraph = GetNavGraph();
	FVector EndLocation = NavGraph->GetRandomPointInBounds();
	
	MoveToDesired(EndLocation);
}

FVector UAnimalMovementComponent::GetRandomVectorInRange(FVector location, float range)
{
		



	return FVector();
}

bool UAnimalMovementComponent::HasWaypoints()
{
	return WayPoints.empty();
}

bool UAnimalMovementComponent::CurrentWayPointSet()
{
	return CurrentWayPoint.IsSet();
}

bool UAnimalMovementComponent::HasReachedDestination()
{
	if (!TargetLocation) return true;
	float Dist = FVector::Dist2D(TargetLocation.GetValue(), GetOwner()->GetActorLocation());
	//UE_LOG(LogTemp, Warning, TEXT("Distance = %f"), Dist);
	if (Dist < AcceptableRadius)
	{
		return true;
	}
	else return false;		
}

// Called every frame
void UAnimalMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (WayPoints.empty() && !CurrentWayPoint.IsSet()) //check queue if empty
	{
		bIsMoving = false;
		return;
	}

	if (!bIsMoving) //gets new waypoint if not moving?
	{
		bIsMoving = true;
		UE_LOG(LogTemp, Warning, TEXT("StartedMoving"))
		CurrentWayPoint = WayPoints.front();
		WayPoints.pop();
	}	
	FVector CurrentLocation = GetOwner()->GetActorLocation();

	DirToWayPoint = CurrentWayPoint.GetValue() - CurrentLocation;

	if (DirToWayPoint.Size() <= AcceptableRadius)
	{
		bIsMoving = false;
		UE_LOG(LogTemp, Warning, TEXT("StoppedMoving"));
		CurrentWayPoint.Reset();
		return;
	}

	DirToWayPoint.Normalize(); //Normalize to avoid faster diagonal movement

	GetOwner()->AddActorWorldOffset(DirToWayPoint * MovementSpeed * DeltaTime);
}