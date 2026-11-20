// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/FiniteStateMachine/Ai_StateMachine.h"
#include "Animal_Rabbit.h"

// Sets default values for this component's properties
UAi_StateMachine::UAi_StateMachine()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAi_StateMachine::BeginPlay()
{
	Super::BeginPlay();

	// ...
	Owner = Cast<AAnimal_Rabbit>(GetOwner());

	//EStates RandomState = static_cast<EStates>(FMath::RandRange(0,3))

	ChangeState(EStates::Idle);
}


// Called every frame
void UAi_StateMachine::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (CurrentState) CurrentState->OnStateTick(DeltaTime);
}

void UAi_StateMachine::ChangeState(EStates newstate)
{
	if (CurrentState) CurrentState->OnStateExit();
	switch (newstate)
	{
	case EStates::Idle:
		CurrentState = new State_Idle;
		CurrentState->OnStateEnter(Owner);
		break;
	case EStates::Roam:
		CurrentState = new State_Roam;
		CurrentState->OnStateEnter(Owner);
		break;
	default:
		return;
		break;
	}
}

void UAi_StateMachine::RandomState()
{
	EStates RandomState = static_cast<EStates>(FMath::RandRange(0, 1));
	ChangeState(RandomState);
}

