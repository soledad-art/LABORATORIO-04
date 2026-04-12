// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemigoMerodeador.h"
#include "Components/StaticMeshComponent.h"

AEnemigoMerodeador::AEnemigoMerodeador()
{
	// CAMBIO DE MALLA: Cono / Pirámide
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone'"));
	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}

	VelocidadMovimiento = 200.0f;
}

void AEnemigoMerodeador::Mover(float DeltaTime)
{
	// 1. Obtener dirección al objetivo
	FVector UbicacionActual = GetActorLocation();
	FVector Destino = PuntosRuta[IndicePuntoRutaActual];
	FVector DireccionHaciaDestino = (Destino - UbicacionActual).GetSafeNormal();

	// 2. Calcular vector lateral para el ZigZag (perpendicular al movimiento)
	FVector Derecha = FVector::CrossProduct(DireccionHaciaDestino, FVector::UpVector);

	// 3. Calcular oscilación
	TiempoAcumulado += DeltaTime;
	float Oscilacion = FMath::Sin(TiempoAcumulado * FrecuenciaEsquive) * AmplitudEsquive;

	// 4. Combinar avance + desplazamiento lateral
	FVector NuevaPosicion = UbicacionActual + (DireccionHaciaDestino * VelocidadMovimiento * DeltaTime) + (Derecha * Oscilacion * DeltaTime);

	SetActorLocation(NuevaPosicion);

	// 5. Rotación heredada del padre (Especializado)
	AddActorLocalRotation(FRotator(0, VelocidadRotacion * DeltaTime, 0));

	// Comprobar si llegó al punto
	if (FVector::Dist(UbicacionActual, Destino) < Tolerancia)
	{
		IndicePuntoRutaActual = (IndicePuntoRutaActual + 1) % PuntosRuta.Num();
	}
}