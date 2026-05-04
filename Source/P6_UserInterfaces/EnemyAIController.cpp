// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIController.h"

#include "Enemy.h"

AEnemyAIController::AEnemyAIController()
{
	PrimaryActorTick.bCanEverTick = true;
	
	//  first create a sight configuration and set up perception component
	SightConfiguration = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SetPerceptionComponent(*CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("Perception Component")));
		
	//  set up our dominant sense to be sight and then finally configure all our changes
	SightConfiguration->SightRadius = SightRadius;
	SightConfiguration->LoseSightRadius = LoseSightRadius;
	SightConfiguration->PeripheralVisionAngleDegrees = FieldOfView;
	SightConfiguration->SetMaxAge(SightAge);
	
	SightConfiguration->DetectionByAffiliation.bDetectEnemies = true;
	SightConfiguration->DetectionByAffiliation.bDetectFriendlies = true;
	SightConfiguration->DetectionByAffiliation.bDetectNeutrals = true;
	
	GetPerceptionComponent()->SetDominantSense(*SightConfiguration->GetSenseImplementation());
	GetPerceptionComponent()->ConfigureSense(*SightConfiguration);
}

void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();
	//UE_LOG(LogTemp, Warning, TEXT("AIController Begin Play is working"));
	
	// Get access to the world navigation system, 
	// then we tell our AI to use the provided blackboard  and start running the behaviour tree, 
	// Finally, we bind our perception update to our senses update function to check what we actually saw!
	NavigationSystem = Cast<UNavigationSystemV1>(GetWorld()->GetNavigationSystem());
	UseBlackboard(AIBlackboard, BlackboardComponent);
	RunBehaviorTree(BehaviourTree);
	
	//UE_LOG(LogTemp, Warning, TEXT("AIController BehaviourTree is ran"));
	
	GetPerceptionComponent()->OnPerceptionUpdated.AddDynamic(this, &AEnemyAIController::OnSensesUpdated);
}

void AEnemyAIController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	// If our player can be seen we will tell the AI controller to update the Blackboard with the current player position.
	if(TargetPlayer)
	{
		BlackboardComponent->SetValueAsVector("PlayerPosition",TargetPlayer->GetActorLocation());
	}
}

FRotator AEnemyAIController::GetControlRotation() const
{
	if(GetPawn())
	{
		return FRotator(0, GetPawn()->GetActorRotation().Yaw,0);
	}
	
	return Super::GetControlRotation();
}

void AEnemyAIController::GenerateNewRandomLocation()
{
	// check to see if our navigation system has been set
	if(NavigationSystem && GetPawn())
	{
		// get a random point within patrol distance of our enemy, 
		// then set our blackboard's PatrolPoint variable = this location, again so we can use it in our behaviour tree!
		FNavLocation ReturnLocation;
		NavigationSystem->GetRandomReachablePointInRadius (GetPawn()->GetActorLocation(), PatrolDistance,ReturnLocation);
		BlackboardComponent->SetValueAsVector("PatrolPoint", ReturnLocation.Location);
	}
}

void AEnemyAIController::OnSensesUpdated(const TArray<AActor*>& UpdatedActors)
{
	// we assume that  if a sense has been updated then we’ve found or lost the player
	TargetPlayer = nullptr;	// forget our target player
	BlackboardComponent->SetValueAsBool("ChasePlayer", false);	
	
	// loop through all actors that have been sensed in this update
	for(AActor* Actor : UpdatedActors)
	{
		// If one of them is a Pawn AND it is the Player we then set it to be our 
		// TargetPlayer and update the Blackboard.
		if(APawn* SensedPawn = Cast<APawn>(Actor)) {
			if(SensedPawn->IsPlayerControlled()) {
				TargetPlayer = SensedPawn;
				BlackboardComponent->SetValueAsBool("ChasePlayer", true);
				BlackboardComponent->SetValueAsVector("PlayerPosition",
				TargetPlayer->GetActorLocation());
			}
		}
	}
}

void AEnemyAIController::UpdateShootCheck()
{
	BlackboardComponent->SetValueAsBool("ShootPossible", false);
	if (!TargetPlayer || !GetPawn())
		return;
	
	// if location from Enemy and Player is kess tha 500 the shoot
	if (FVector::Dist(TargetPlayer->GetActorLocation(), GetPawn()->GetActorLocation()) < 500)
	{
		BlackboardComponent->SetValueAsBool("ShootPossible", true);
	}

}

void AEnemyAIController::Shoot()
{
	
	if (TargetPlayer && GetPawn())
	{
		if (AEnemy* CurrentPawn = Cast<AEnemy>(GetPawn()))
		{
			CurrentPawn->Shoot(TargetPlayer);
		}
	}
}

void AEnemyAIController::UpdateReloadBoolNLocation()
{
	UE_LOG(LogTemp, Warning, TEXT("UpdateReloadBoolNLocation in AIEnemy Ctrl"));
	BlackboardComponent->SetValueAsBool("NeedAmmoReload", false);
	if (AEnemy* CurrentPawn = Cast<AEnemy>(GetPawn()))
	{
		if (CurrentPawn->CurrentAmmo <=0)
		{
			BlackboardComponent->SetValueAsBool("NeedAmmoReload", true);
			BlackboardComponent->SetValueAsVector("ReloadLocation", FVector(-1500,-1370,0));
		}
	}
}

void AEnemyAIController::Reload()
{
	UE_LOG(LogTemp, Warning, TEXT("Reload in AIEnemy Ctrl"));
	if (AEnemy* CurrentPawn = Cast<AEnemy>(GetPawn()))
		CurrentPawn->ReloadAmmo();
}
