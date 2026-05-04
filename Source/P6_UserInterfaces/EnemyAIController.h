// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "NavigationSystem.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyAIController.generated.h"

/**
 * 
 */
UCLASS()
class P6_USERINTERFACES_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	AEnemyAIController();
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual FRotator GetControlRotation() const override;
	void GenerateNewRandomLocation();
	
	UFUNCTION()
	void OnSensesUpdated(const TArray<AActor*>& UpdatedActors);  // OnSensesUpdated is a function that will be called when our AI sight updates
	
	
	// first four variables are setting for our enemy’s eyes:
	//	-	how far they can see, 
	//	-	how long they remember what they saw, and 
	//	-	their field of view
	UPROPERTY(EditAnywhere)
	float SightRadius = 500;
	
	UPROPERTY(EditAnywhere)
	float SightAge = 3.5;
	
	UPROPERTY(EditAnywhere)
	float LoseSightRadius = SightRadius + 50;
	
	UPROPERTY(EditAnywhere)
	float FieldOfView = 45;
	
	//  variable for how far we want them to patrol
	float PatrolDistance = 2000;
	
	// variable for our enemy’s eyeballs, their new blackboard data, behaviour tree, and blackboard component 
	UPROPERTY(EditAnywhere)
	UAISenseConfig_Sight* SightConfiguration;
	
	UPROPERTY(EditAnywhere)
	UBlackboardData* AIBlackboard;
	
	UPROPERTY(EditAnywhere)
	UBehaviorTree* BehaviourTree;
	
	UPROPERTY()
	UBlackboardComponent* BlackboardComponent;
	
	
	UPROPERTY()
	UNavigationSystemV1* NavigationSystem;
	
	UPROPERTY()
	APawn* TargetPlayer;
	
	void UpdateShootCheck();
	
	void Shoot();
	
	void UpdateReloadBoolNLocation();
	
	void Reload();
	
};
