// Fill out your copyright notice in the Description page of Project Settings.


#include "JumpPoint.h"

void AJumpPoint::BeginPlay()
{
	Super::BeginPlay();
	
	CopyLinkPoints();
	
	// we bind our LinkReached function to the OnSmartLinkReached event, so LinkReached() gets called 
	// whenever this link is reached by one of our enemies
	OnSmartLinkReached.AddDynamic(this, &AJumpPoint::LinkReached);
}

void AJumpPoint::LinkReached(AActor* Agent, const FVector& Destination)
{
	ACharacter* Enemy = Cast<ACharacter>(Agent);
	if (Enemy)
	{
		//  if our agent is a character, and if so we get the suggested projectile velocity to match the arc towards the destination
		FVector LaunchVelocity;
		UGameplayStatics::SuggestProjectileVelocity_CustomArc (GetWorld(), LaunchVelocity,Enemy->GetMesh()->GetComponentLocation(), Destination);
		LaunchVelocity.Z *= 1.2;
		
		// launch our character towards that location
		Enemy->LaunchCharacter(LaunchVelocity, true, true);
	}
}

void AJumpPoint::CopyLinkPoints()
{
	// PointLinks.Num(): Returns how many elements are in the PointLinks array
	// GetSmartLinkComp(): Returns a pointer to a Smart Link Component
	if (PointLinks.Num() && GetSmartLinkComp())
	{
		GetSmartLinkComp()->Modify();
		GetSmartLinkComp()->SetLinkData(PointLinks[0].Left,PointLinks[0].Right, PointLinks[0].Direction);
	}
}
