#include "Pippo.h"

// Sets default values
APippo::APippo()
{
	// Permitir que el Tick se ejecute
	PrimaryActorTick.bCanEverTick = true;

	// Inicialización de la Malla (Encapsulación)
	MallaPippo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaPippoVisual"));
	RootComponent = MallaPippo;

	// Cargar una malla por defecto (Cubo) para que no sea invisible
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
	if (MeshAsset.Succeeded())
	{
		MallaPippo->SetStaticMesh(MeshAsset.Object);
	}

	// Valores iniciales encapsulados
	VelocidadBase = 200.0f;
	NombreEntidad = TEXT("Entidad Pippo Base");
}

// Called when the game starts or when spawned
void APippo::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("Pippo '%s' ha entrado al juego."), *NombreEntidad);
}

// Called every frame
void APippo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Aquí NO llamamos a AccionPrincipal, ya que el GameMode la llamará 
	// recorriendo el TArray para demostrar polimorfismo.
}

/** * Implementación base de la acción principal.
 * Los hijos Pip1 y Pip2 ignorarán esto o lo extenderán usando Super::AccionPrincipal.
 */
void APippo::AccionPrincipal(float DeltaTime)
{
	// Movimiento básico hacia adelante por defecto
	FVector NuevaUbicacion = GetActorLocation() + (GetActorForwardVector() * VelocidadBase * DeltaTime);
	SetActorLocation(NuevaUbicacion);
}