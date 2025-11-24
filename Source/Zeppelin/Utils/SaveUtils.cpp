#include "SaveUtils.hpp"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonWriter.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

namespace SaveUtils {
	void SaveMapToJSON(const TArray<TArray<CellTypes>>& map, const FString& fileName) {
		
		FString OutputString;
		TSharedRef<TJsonWriter<>> JsonWriter = TJsonWriterFactory<>::Create(&OutputString);

		JsonWriter->WriteObjectStart();
		JsonWriter->WriteArrayStart(TEXT("Map"));

		for (int32 h = 0; h < map.Num(); ++h) {

			JsonWriter->WriteArrayStart();
			for (int32 w = 0; w < map[0].Num(); ++w) {
				JsonWriter->WriteValue(static_cast<uint8_t>(map[h][w]));
			}
			JsonWriter->WriteArrayEnd();
		}

		JsonWriter->WriteArrayEnd();
		JsonWriter->WriteObjectEnd();

		JsonWriter->Close();

		FString SavePath = FPaths::ProjectDir() + "/Maps/" + fileName +".json";
		FFileHelper::SaveStringToFile(OutputString, *SavePath);
	}

    bool LoadMapFromJson(TArray<TArray<CellTypes>>& map, const FString& fileName)
    {
        FString LoadPath = FPaths::ProjectDir() + "/Maps/" + fileName + ".json";
        FString JsonContent;

        if (!FFileHelper::LoadFileToString(JsonContent, *LoadPath))
        {
            UE_LOG(LogTemp, Error, TEXT("Failed to load JSON file: %s"), *LoadPath);
            return false;
        }

        TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonContent);

        TSharedPtr<FJsonObject> RootObject;
        if (!FJsonSerializer::Deserialize(Reader, RootObject) || !RootObject.IsValid())
        {
            UE_LOG(LogTemp, Error, TEXT("Invalid JSON format in %s"), *LoadPath);
            return false;
        }

        const TArray<TSharedPtr<FJsonValue>>* Rows;
        if (!RootObject->TryGetArrayField(TEXT("Map"), Rows))
        {
            UE_LOG(LogTemp, Error, TEXT("Missing 'Map' field in %s"), *LoadPath);
            return false;
        }

        map.Empty();

        // TODO : Check for size coincedence?
        for (const TSharedPtr<FJsonValue>& RowValue : *Rows)
        {
            const TArray<TSharedPtr<FJsonValue>>* Cells;
            if (!RowValue->TryGetArray(Cells)) continue;

            TArray<CellTypes> RowData;
            for (const TSharedPtr<FJsonValue>& CellValue : *Cells)
            {
                // TODO : Failed cast?
                uint8_t cell;
                CellValue->TryGetNumber(cell);
                RowData.Add(static_cast<CellTypes>(cell));
            }

            map.Add(RowData);
        }

        return true;
    }
}
