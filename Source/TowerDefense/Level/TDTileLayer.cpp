#include "Level/TDTileLayer.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"

ATDTileLayer::ATDTileLayer()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Root->SetMobility(EComponentMobility::Static);
	RootComponent = Root;
}

void ATDTileLayer::ClearTiles()
{
	for (UInstancedStaticMeshComponent* Component : TileComponents)
	{
		if (IsValid(Component))
		{
			RemoveInstanceComponent(Component);
			Component->DestroyComponent();
		}
	}
	TileComponents.Reset();
}

void ATDTileLayer::AddTile(UStaticMesh* Mesh, const FTransform& WorldTransform)
{
	if (!IsValid(Mesh))
	{
		return;
	}

	TObjectPtr<UInstancedStaticMeshComponent>* Existing = TileComponents.FindByPredicate(
		[Mesh](const UInstancedStaticMeshComponent* Component) { return Component && Component->GetStaticMesh() == Mesh; });
	UInstancedStaticMeshComponent* Component = Existing ? Existing->Get() : nullptr;
	if (!Component)
	{
		Component = NewObject<UInstancedStaticMeshComponent>(this, NAME_None, RF_Transactional);
		Component->SetMobility(EComponentMobility::Static);
		Component->SetStaticMesh(Mesh);
		Component->SetupAttachment(Root);
		Component->RegisterComponent();
		AddInstanceComponent(Component);
		TileComponents.Add(Component);
	}
	Component->AddInstance(WorldTransform, true);
}

int32 ATDTileLayer::GetTileCount() const
{
	int32 Count = 0;
	for (const UInstancedStaticMeshComponent* Component : TileComponents)
	{
		Count += Component ? Component->GetInstanceCount() : 0;
	}
	return Count;
}
