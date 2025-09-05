#include "ExhibitionGameInstance.h"

void UExhibitionGameInstance::ResetVisited()
{
	VisitedStations.Empty();
	CorrectStations.Empty();
	OnSessionStatsChanged.Broadcast();
}

void UExhibitionGameInstance::MarkVisited(FName Id)
{
	if (Id.IsNone()) return;
	const int32 Before = VisitedStations.Num();
	VisitedStations.Add(Id);
	if (VisitedStations.Num() != Before)
		OnSessionStatsChanged.Broadcast();
}

void UExhibitionGameInstance::MarkAnswered(FName Id, bool bCorrect)
{
	if (Id.IsNone()) return;
	const int32 Before = CorrectStations.Num();
	if (bCorrect) CorrectStations.Add(Id);
	else          CorrectStations.Remove(Id); // only count when correct
	if (CorrectStations.Num() != Before)
		OnSessionStatsChanged.Broadcast();
}

void UExhibitionGameInstance::SetTotalStations(int32 Count)
{
	TotalStations = FMath::Max(0, Count);
	OnSessionStatsChanged.Broadcast();
}
bool UExhibitionGameInstance::HasVisited(FName StationId) const
{
	return !StationId.IsNone() && VisitedStations.Contains(StationId);
}
