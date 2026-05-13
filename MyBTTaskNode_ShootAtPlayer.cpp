// Fill out your copyright notice in the Description page of Project Settings.

#include "ShooterAI.h"
#include "ShooterSamCharacter.h"
#include "MyBTTaskNode_ShootAtPlayer.h"

UMyBTTaskNode_ShootAtPlayer::UMyBTTaskNode_ShootAtPlayer()
{
	NodeName = TEXT("Shoot at Player");
}


EBTNodeResult::Type UMyBTTaskNode_ShootAtPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);

	EBTNodeResult::Type Result = EBTNodeResult::Failed;

	AShooterAI* OwnerController = Cast<AShooterAI>(OwnerComp.GetAIOwner());
	if (OwnerController)
	{
		AShooterSamCharacter* OwnerCharacter = OwnerController->MyCharacter;
		AShooterSamCharacter* PlayerCharacter = OwnerController->PlayerCharacter;

		if (OwnerCharacter && PlayerCharacter && PlayerCharacter->bIsAlive)
		{
			OwnerCharacter->Shoot();
			Result = EBTNodeResult::Succeeded;
		}
	}

	return Result;
}