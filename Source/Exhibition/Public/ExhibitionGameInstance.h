#pragma once
#include "Engine/GameInstance.h"
#include "ExhibitionGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSessionStatsChanged);

UCLASS()
class EXHIBITION_API UExhibitionGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category="Session")
	bool HasVisited(FName StationId) const;
	
	UPROPERTY(BlueprintAssignable, Category="Session")
	FOnSessionStatsChanged OnSessionStatsChanged;

	UFUNCTION(BlueprintCallable, Category="Session") void ResetVisited();
	UFUNCTION(BlueprintCallable, Category="Session") void MarkVisited(FName Id);
	UFUNCTION(BlueprintCallable, Category="Session") void MarkAnswered(FName Id, bool bCorrect);

	UFUNCTION(BlueprintCallable, Category="Session") int32 GetTotalStations()   const { return TotalStations; }
	UFUNCTION(BlueprintCallable, Category="Session") int32 GetVisitedCount()   const { return VisitedStations.Num(); }
	UFUNCTION(BlueprintCallable, Category="Session") int32 GetCorrectCount()   const { return CorrectStations.Num(); }
	UFUNCTION(BlueprintCallable, Category="Session") int32 GetRemainingCount() const { return FMath::Max(0, TotalStations - VisitedStations.Num()); }

	UFUNCTION(BlueprintCallable, Category="Session") void SetTotalStations(int32 Count);

private:
	TSet<FName> VisitedStations;
	TSet<FName> CorrectStations;   // stations answered correctly
	int32 TotalStations = 0;
};
