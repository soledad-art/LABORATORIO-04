// Fill out your copyright notice in the Description page of Project Settings.


#include "Pip1.h"
#include "Kismet/GameplayStatics.h"

APip1::APip1()
{

	NombreEntidad = TEXT("Pip1: Perseguidor");
	VelocidadBase = 350.0f; // Más rápido que el padre
}

void APip1::AccionPrincipal(float DeltaTime)
{
	// Buscamos al jugador en el mundo
	APawn* MiNaveJugador = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (MiNaveJugador)
	{
		FVector PosicionJugador = MiNaveJugador->GetActorLocation();
		FVector PosicionMia = GetActorLocation();

		float DistanciaAlJugador = FVector::Dist(PosicionJugador, PosicionMia);

		// Si el jugador está cerca, lo perseguimos
		if (DistanciaAlJugador < DistanciaDeteccion)
		{
			FVector Direccion = (PosicionJugador - PosicionMia).GetSafeNormal();
			FVector NuevaPos = PosicionMia + (Direccion * VelocidadBase * DeltaTime);

			// Rotar ligeramente hacia el jugador para que se vea real
			FRotator NuevaRot = Direccion.Rotation();

			SetActorLocation(NuevaPos);
			SetActorRotation(NuevaRot);

			GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Red, TEXT("Pip1: Objetivo fijado, persiguiendo..."));
		}
	}
}