// Fill out your copyright notice in the Description page of Project Settings.


#include "State_Roam.h"
#include "Animal_Rabbit.h"
#include "State_Roam.h"

UAnimalMovementComponent* MoveComp;
FVector Location;

void State_Roam::OnStateEnter(AAnimal_Rabbit* inanimal)
{
	AbstractState::OnStateEnter(inanimal);

	UE_LOG(LogTemp, Warning, TEXT("Entered Roam State"));

	MoveComp = Animal->GetMovementComp();
	MoveComp->MoveToRandom();
}

void State_Roam::OnStateTick(float deltatime)
{
	if (!MoveComp) return;
	if (MoveComp->HasReachedDestination())
	{
		UAi_StateMachine* StateMachine = Animal->GetStateMachine();
		if (StateMachine)StateMachine->RandomState();
		UE_LOG(LogTemp, Warning, TEXT("Destination = X:%f,Y:%f,Z:%f"), Location.X, Location.Y, Location.Z);
	}
}

void State_Roam::OnStateExit()
{
	Animal = nullptr;
	MoveComp = nullptr;
}
