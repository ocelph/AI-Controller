// Fill out your copyright notice in the Description page of Project Settings.


#include "ReloadlBTTaskNode.h"

#include "EnemyAIController.h"

EBTNodeResult::Type UReloadlBTTaskNode::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	//  tell the AI Controller to run its shoot logic and return a result. If there is no valid Behaviour Tree or Controller we return a failed state instead
	UBehaviorTreeComponent* BTComp = &OwnerComp;
	if(!BTComp)
		return EBTNodeResult::Failed;
	
	AEnemyAIController* BTController = Cast<AEnemyAIController>(BTComp->GetOwner());
	
	if(!BTController)
		return EBTNodeResult::Failed;
	
	BTController->Reload();
	return EBTNodeResult::Succeeded;
}
