// Fill out your copyright notice in the Description page of Project Settings.


#include "Animal_Rabbit.h"

AAnimal_Rabbit::AAnimal_Rabbit()
{
	AIComponent = CreateDefaultSubobject<UAi_StateMachine>(TEXT("AIComponent"));
}

AAnimal_Rabbit::~AAnimal_Rabbit()
{

}

UAi_StateMachine* AAnimal_Rabbit::GetStateMachine()
{
	if (AIComponent) return AIComponent;
	else return nullptr;
}

UAnimalMovementComponent* AAnimal_Rabbit::GetMovementComp()
{
	if (MovementComponent) return MovementComponent;
	else return nullptr;
}



void AAnimal_Rabbit::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("Rabbit"));
}
