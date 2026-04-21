// Fill out your copyright notice in the Description page of Project Settings.


#include "GenerateRandomLocationBTTaskNode.h"

#include "EnemyAIController.h"

EBTNodeResult::Type UGenerateRandomLocationBTTaskNode::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	//  first get a reference to the behaviour tree component, 
	//  and if that returns null, we say our node has failed
	UBehaviorTreeComponent* BTComp = &OwnerComp;
	if(!BTComp)
	{
		return EBTNodeResult::Failed;
	}
	
	// If it’s not null, then we get our EnemyAIController 
	// and if again that is null, we say our task failed). 
	AEnemyAIController* BTController = Cast<AEnemyAIController>(BTComp->GetOwner());
	if(!BTController)
	{
		return EBTNodeResult::Failed;
	}
	
	// call GenerateNewRandomLocation() from the controller and say our task succeeded.
	BTController->GenerateNewRandomLocation();
	
	return EBTNodeResult::Succeeded;
}
