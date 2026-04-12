// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AEnemigo::AEnemigo()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));

	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}



}

// Called when the game starts or when spawned
void AEnemigo::BeginPlay()
{
	Super::BeginPlay();

	CargarRuta();
}

// Called every frame
void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Mover(DeltaTime);
}

void AEnemigo::CargarRuta()
{
    PosicionInicial = GetActorLocation();
    PuntosRuta.Empty();

    // Agregar punto inicial
    PuntosRuta.Add(PosicionInicial);

    // Generar 10 waypoints aleatorios (líneas rectas H/V/D)
    for (int32 i = 0; i < 10; i++)
    {
        float X = FMath::RandRange(WorldLimitesMin.X, WorldLimitesMax.X);
        float Y = FMath::RandRange(WorldLimitesMin.Y, WorldLimitesMax.Y);
        FVector NuevoPuntoRuta(X, Y, PosicionInicial.Z);  // Mantiene altura
        PuntosRuta.Add(NuevoPuntoRuta);
    }

    IndicePuntoRutaActual = 1;
}

void AEnemigo::Mover(float DeltaTime)
{
    FVector UbicacionActual = GetActorLocation();

    // ESTADO A: FORMACIÓN (Va hacia el Pawn)
    if (!bMovimientoAutonomo)
    {
        float Distancia = FVector::Dist(UbicacionActual, PosicionDestinoGameMode);

        if (Distancia > Tolerancia)
        {
            FVector Direccion = (PosicionDestinoGameMode - UbicacionActual).GetSafeNormal();
            // Usamos VelocidadFormacion para que lleguen rápido
            FVector NuevaUbicacion = UbicacionActual + (Direccion * VelocidadFormacion * DeltaTime);
            SetActorLocation(NuevaUbicacion);
        }
    }
    // ESTADO B: MOVIMIENTO INDEPENDIENTE (Patrulla con Oscilación)
    else if (PuntosRuta.Num() > 1)
    {
        FVector UbicacionDestino = PuntosRuta[IndicePuntoRutaActual];
        float Distancia = FVector::Dist(UbicacionActual, UbicacionDestino);

        if (Distancia <= Tolerancia)
        {
            IndicePuntoRutaActual = (IndicePuntoRutaActual + 1) % PuntosRuta.Num();
        }
        else
        {
            // --- PROPUESTA PARTICULAR PARA EXPLICAR ---
            TiempoOscilacion += DeltaTime;

            // 1. Dirección básica al punto
            FVector DireccionBase = (UbicacionDestino - UbicacionActual).GetSafeNormal();

            // 2. Movimiento ondulatorio lateral (Efecto serpiente/ola)
            FVector Derecha = FVector::CrossProduct(DireccionBase, FVector::UpVector);
            float Amplitud = 5.0f; // Qué tan ancho es el zig-zag
            FVector Oscilacion = Derecha * FMath::Sin(TiempoOscilacion * 3.0f) * Amplitud;

            // 3. Aplicar movimiento
            FVector NuevaUbicacion = UbicacionActual + (DireccionBase * VelocidadPatrulla * DeltaTime) + Oscilacion;
            SetActorLocation(NuevaUbicacion);
        }
    }
}

void AEnemigo::Disparar()
{
    UE_LOG(LogTemp, Warning, TEXT("Enemigo disparando"));
}