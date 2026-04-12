// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemigoEscudo.h"
#include "Components/StaticMeshComponent.h"

AEnemigoEscudo::AEnemigoEscudo()
{
	// CAMBIO DE MALLA: Esfera
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Sphere.Shape_Sphere'"));
	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}

	VelocidadMovimiento = 150.0f;
	VelocidadRotacion = 100.0f; // Gira más rápido
}

void AEnemigoEscudo::Mover(float DeltaTime)
{
	// 1. Lógica de pulso visual (Cambio de escala polimórfico)
	TiempoAcumulado += DeltaTime;
	float FactorEscala = 1.0f + (FMath::Sin(TiempoAcumulado * 8.0f) * 0.15f);
	SetActorScale3D(FVector(FactorEscala));

	// 2. Movimiento Orbital
	FVector UbicacionActual = GetActorLocation();
	FVector Destino = PuntosRuta[IndicePuntoRutaActual];

	FVector DireccionHaciaDestino = (Destino - UbicacionActual).GetSafeNormal();
	FVector TangenteOrbita = FVector::CrossProduct(DireccionHaciaDestino, FVector::UpVector);

	// Se mueve hacia el destino pero con una fuerza lateral constante que lo hace orbitar
	FVector Desplazamiento = (DireccionHaciaDestino + (TangenteOrbita * 0.7f)).GetSafeNormal();

	SetActorLocation(UbicacionActual + (Desplazamiento * VelocidadMovimiento * DeltaTime));

	// 3. Rotación del padre
	AddActorLocalRotation(FRotator(0, VelocidadRotacion * DeltaTime, 0));

	if (FVector::Dist(UbicacionActual, Destino) < (Tolerancia + RadioOrbita))
	{
		IndicePuntoRutaActual = (IndicePuntoRutaActual + 1) % PuntosRuta.Num();
	}
}