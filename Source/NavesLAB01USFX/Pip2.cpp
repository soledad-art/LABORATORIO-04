// Fill out your copyright notice in the Description page of Project Settings.


#include "Pip2.h"
#include "Kismet/GameplayStatics.h"
#include "NavesLAB01USFXPawn.h"

APip2::APip2()
{
	PrimaryActorTick.bCanEverTick = true;
	// Personalización de atributos heredados
	NombreEntidad = TEXT("Pip2: Nave Espejo (Mimic)");

	// Valores encapsulados propios de Pip2
	OffsetX = 400.0f;
	VelocidadInterpolacion = 5.0f;
}

void APip2::AccionPrincipal(float DeltaTime)
{
	// 1. Obtener referencia al Pawn del jugador
	AActor* PlayerActor = UGameplayStatics::GetActorOfClass(GetWorld(), ANavesLAB01USFXPawn::StaticClass());

	if (PlayerActor)
	{
		// 2. Obtener posiciones actuales
		FVector PosJugador = PlayerActor->GetActorLocation();
		FVector PosMia = GetActorLocation();

		// 3. CALCULAR DESTINO (Lógica de Espejo):
		// - Queremos estar frente al jugador (PosJugador.X + OffsetX)
		// - Queremos imitar su movimiento lateral (PosJugador.Y)
		// - Mantenemos nuestra propia altura (PosMia.Z)
		FVector PosicionDestino = FVector(PosJugador.X + OffsetX, PosJugador.Y, PosMia.Z);

		// 4. MOVIMIENTO SUAVE (Interpolación):
		// Esto evita que la nave se teletransporte; en su lugar, "vuela" hacia la posición
		FVector NuevaPosicion = FMath::VInterpTo(
			PosMia,
			PosicionDestino,
			DeltaTime,
			VelocidadInterpolacion
		);

		// Aplicar la nueva posición
		SetActorLocation(NuevaPosicion);

		// 5. DEBUG VISUAL: Para que el ingeniero vea que el polimorfismo está activo
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(2, 0.01f, FColor::Yellow, TEXT("Pip2: Espejo Activo"));
		}
	}
	else
	{
		// Si ves esto en ROJO, el problema es que el código no encuentra tu nave
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(2, 0.01f, FColor::Red, TEXT("Pip2 ERROR: No encuentro al Jugador"));
		}
	}
	
}