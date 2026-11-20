// Fill out your copyright notice in the Description page of Project Settings.


#include "State_Roam.h"
#include "Animal_Rabbit.h"
#include "State_Roam.h"

UAnimalMovementComponent* MoveComp;

void State_Roam::OnStateEnter(AAnimal_Rabbit* inanimal)
{
	AbstractState::OnStateEnter(inanimal);

	UE_LOG(LogTemp, Warning, TEXT("Entered Roam State"));

	MoveComp = Animal->GetMovementComp();
	MoveComp->MoveToRandom();
}

void State_Roam::OnStateTick(float deltatime)
{
	//if (!MoveComp->HasWaypoints() && !MoveComp->CurrentWayPointSet()) //check queue if empty
	//{
	//	UAi_StateMachine* StateMachine = Animal->GetStateMachine();
	//	if (StateMachine)StateMachine->RandomState();
	//}
}

void State_Roam::OnStateExit()
{
	Animal = nullptr;
	MoveComp = nullptr;
}
