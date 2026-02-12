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

    void SaveHexMapToJSON(int32 height, int32 width, const std::vector<ETerrainType>& map, const FString& fileName)
    {
        FString OutputString;
        TSharedRef<TJsonWriter<>> JsonWriter = TJsonWriterFactory<>::Create(&OutputString);

        JsonWriter->WriteObjectStart();

        JsonWriter->WriteObjectStart(TEXT("Map"));
        JsonWriter->WriteValue(TEXT("Type"), TEXT("Hex"));
        JsonWriter->WriteValue(TEXT("Height"), height);
        JsonWriter->WriteValue(TEXT("Width"), width);
        JsonWriter->WriteObjectEnd();

        JsonWriter->WriteArrayStart(TEXT("Tiles"));

        for (int32 h = 0; h < height; ++h) {

            JsonWriter->WriteArrayStart();
            for (int32 w = 0; w < width; ++w) {
                JsonWriter->WriteValue(static_cast<uint8_t>(map[h * width + w]));
            }
            JsonWriter->WriteArrayEnd();
        }

        JsonWriter->WriteArrayEnd();

        JsonWriter->WriteObjectEnd();

        JsonWriter->Close();

        FString SavePath = FPaths::ProjectDir() + "/Maps/" + fileName + ".json";
        FFileHelper::SaveStringToFile(OutputString, *SavePath);

        if (GEngine) {
            GEngine->AddOnScreenDebugMessage(
                -1,
                3.0f,
                FColor::Green,
                FString::Format( TEXT("Map saved successfully to file: {0}"), { SavePath })
            );
        }
    }

    bool LoadHexMapFromJson(int32 height, int32 width, std::vector<ETerrainType>& map, const FString& fileName)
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

        const TSharedPtr<FJsonObject>* MapObject;
        if (!RootObject->TryGetObjectField(TEXT("Map"), MapObject))
        {
            return false;
        }

        FString type;
        if (!(*MapObject)->TryGetStringField(TEXT("Type"), type)) {
            UE_LOG(LogTemp, Error, TEXT("Can't get map's type from file: %s"), *LoadPath);
            return false;
        }

        if (type != FString(TEXT("Hex"))) {
            UE_LOG(LogTemp, Error, TEXT("Type of the map is not Hex from file: %s"), *LoadPath);
            return false;
        }

        if (!(*MapObject)->TryGetNumberField(TEXT("Height"), height)) {
            UE_LOG(LogTemp, Error, TEXT("Can't get map's height from file: %s"), *LoadPath);
            return false;
        }

        if (!(*MapObject)->TryGetNumberField(TEXT("Width"), width)) {
            UE_LOG(LogTemp, Error, TEXT("Can't get map's width from file: %s"), *LoadPath);
            return false;
        }

        const TArray<TSharedPtr<FJsonValue>>* Rows;
        if (!RootObject->TryGetArrayField(TEXT("Tiles"), Rows))
        {
            UE_LOG(LogTemp, Error, TEXT("Missing 'Tiles' field in %s"), *LoadPath);
            return false;
        }

        map.clear();
        map.reserve(height * width);

        // TODO : Check for size coincedence?
        for (const TSharedPtr<FJsonValue>& RowValue : *Rows)
        {
            const TArray<TSharedPtr<FJsonValue>>* Cells;
            if (!RowValue->TryGetArray(Cells)) continue;

            for (const TSharedPtr<FJsonValue>& CellValue : *Cells)
            {
                // TODO : Failed cast?
                uint8_t cell;
                CellValue->TryGetNumber(cell);
                map.push_back(static_cast<ETerrainType>(cell));
            }
        }

        if (GEngine) {
            GEngine->AddOnScreenDebugMessage(
                -1,
                3.0f,
                FColor::Green,
                FString::Format(TEXT("Map loaded successfully from file: {0}"), { LoadPath })
            );
        }

        return true;
    }
}
