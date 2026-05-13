// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterAI.h"
#include "ShooterSamCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"


AShooterAI::AShooterAI()
{
}

void AShooterAI::BeginPlay()
{
	Super::BeginPlay();

}


// Called every frame
void AShooterAI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

	
void AShooterAI::StartBehaviorTree(AShooterSamCharacter* Player)
{
	if (EnemyAIBehaviorTree)
	{
		MyCharacter = Cast<AShooterSamCharacter>(GetPawn());

		if (Player)
		{
			PlayerCharacter = Player;
		}

		RunBehaviorTree(EnemyAIBehaviorTree);
		UBlackboardComponent* BlackboardComp = GetBlackboardComponent();
		if(BlackboardComp && PlayerCharacter && LineOfSightTo(PlayerCharacter))
		{
			BlackboardComp->SetValueAsVector("PlayerLocation", PlayerCharacter->GetActorLocation());
		}
	}
}