// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterAI.h"
#include "ShooterSamCharacter.h"
#include "BehaviorTree\BlackboardComponent.h"
#include "MyBTService_PlayerLocation.h"

UMyBTService_PlayerLocation::UMyBTService_PlayerLocation()
{
	NodeName = "Get Player Location";
}

void UMyBTService_PlayerLocation::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AShooterAI* OwnerController = Cast<AShooterAI>(OwnerComp.GetAIOwner());
	AShooterSamCharacter* Player = OwnerController->PlayerCharacter;
	UBlackboardComponent* Blackboard = OwnerController->GetBlackboardComponent();

	if (OwnerController && Player && Blackboard)
	{
		Blackboard->SetValueAsVector(GetSelectedBlackboardKey(), Player->GetActorLocation());
	}

}

