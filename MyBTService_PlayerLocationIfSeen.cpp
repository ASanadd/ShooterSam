// Fill out your copyright notice in the Description page of Project Settings.

#include "ShooterAI.h"
#include "ShooterSamCharacter.h"
#include "BehaviorTree\BlackboardComponent.h"
#include "MyBTService_PlayerLocationIfSeen.h"

UMyBTService_PlayerLocationIfSeen::UMyBTService_PlayerLocationIfSeen()
{
	NodeName = "Update Player Location If Seen";
}

void UMyBTService_PlayerLocationIfSeen::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AShooterAI* OwnerController = Cast<AShooterAI>(OwnerComp.GetAIOwner());
	AShooterSamCharacter* Player = OwnerController->PlayerCharacter;
	UBlackboardComponent* Blackboard = OwnerController->GetBlackboardComponent();

	if(OwnerController && Player && Blackboard)
	{
		if(OwnerController->LineOfSightTo(Player))
		{
			OwnerController->SetFocus(Player);
			Blackboard->SetValueAsVector(GetSelectedBlackboardKey(), Player->GetActorLocation());
		}
		else
		{
			OwnerController->ClearFocus(EAIFocusPriority::Gameplay);
			Blackboard->ClearValue(GetSelectedBlackboardKey());
		}
	}

}
