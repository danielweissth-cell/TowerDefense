#include "Level/TDCastle.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Systems/TDSpawnSubsystem.h"

ATDCastle::ATDCastle()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
}

void ATDCastle::BeginPlay()
{
	Super::BeginPlay();

	// All paths lead to the single castle of the level.
	if (UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->OnEnemyReachedPathEnd.AddUObject(this, &ThisClass::HandleEnemyReachedPathEnd);
	}
}

void ATDCastle::HandleEnemyReachedPathEnd(ATDEnemyBase* Enemy)
{
	OnEnemyReachedCastle(Enemy);
}
