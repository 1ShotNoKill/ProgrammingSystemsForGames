// Fill out your copyright notice in the Description page of Project Settings.


#include "TestDynamicGraphGen.h"

// Sets default values
ATestDynamicGraphGen::ATestDynamicGraphGen()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATestDynamicGraphGen::BeginPlay()
{
	Super::BeginPlay();
	
	Length = 500;
	TraceLength = Length / 10;

	FHitResult Hit;
	FVector Start = GetActorLocation();

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	//GetWorld()->LineTraceSingleByChannel(Hit, Start, End, TraceChannel, QueryParams);

	

	//for (int V = 0; V < Length/10; V++)
	//{
	//	FVector VStart = Start;
	//	VStart.X += (V * TraceLength);
	//	FVector VEnd = VStart;
	//	VEnd.X += TraceLength;

	//	DrawDebugLine(GetWorld(), VStart, VEnd, FColor::Red, true);
	//	DrawDebugLine(GetWorld(), VEnd, VEnd + FVector(0,0,100), FColor::Red, true);

	//	for (int H = 0; H < TraceLength; H++)
	//	{
	//		FVector HStart = VStart;
	//		FVector HEnd = VStart;
	//		HEnd.Y += H * TraceLength;

	//		DrawDebugLine(GetWorld(), HStart, HEnd, FColor::Blue, true);
	//		DrawDebugLine(GetWorld(), HEnd, HEnd + FVector(0, 0, 100), FColor::Blue, true);

	//	}

	//}


}

// Called every frame
void ATestDynamicGraphGen::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

