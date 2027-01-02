#pragma once

using namespace geode::prelude;

struct SavedPalette {
    std::string id;
    std::vector<std::string> colors;
    std::string name;
    bool isFavorite;
};

template <>
struct matjson::Serialize<SavedPalette>
{
    static geode::Result<SavedPalette> fromJson(const matjson::Value& value)
    {
        SavedPalette palette;
        GEODE_UNWRAP_INTO(palette.id, value["id"].asString());
        GEODE_UNWRAP_INTO(palette.colors, value["colors"].as<std::vector<std::string>>());
        GEODE_UNWRAP_INTO(palette.name, value["name"].asString());
        GEODE_UNWRAP_INTO(palette.isFavorite, value["isFavorite"].asBool());
        return geode::Ok(palette);
    }

    static matjson::Value toJson(const SavedPalette& value)
    {
        return matjson::makeObject({
            {"id", value.id},
            {"colors", value.colors},
            {"name", value.name},
            {"isFavorite", value.isFavorite}
        });
    }
};

struct PaletteHistoryEntry {
    std::string id;
    std::vector<std::string> colors;
    int64_t createdAt;
};

template <>
struct matjson::Serialize<PaletteHistoryEntry>
{
    static geode::Result<PaletteHistoryEntry> fromJson(const matjson::Value& value)
    {
        PaletteHistoryEntry entry;
        GEODE_UNWRAP_INTO(entry.id, value["id"].asString());
        GEODE_UNWRAP_INTO(entry.colors, value["colors"].as<std::vector<std::string>>());
        GEODE_UNWRAP_INTO(entry.createdAt, value["createdAt"].asInt());
        return geode::Ok(entry);
    }

    static matjson::Value toJson(const PaletteHistoryEntry& value)
    {
        return matjson::makeObject({
            {"id", value.id},
            {"colors", value.colors},
            {"createdAt", value.createdAt}
        });
    }
};

class DataManager {
    public:
        static constexpr size_t MAX_HISTORY = 200;
        static DataManager& get() {
            static DataManager instance;
            return instance;
        }
        std::vector<SavedPalette> m_palettes;
        std::vector<SavedPalette>& load();
        std::vector<SavedPalette> getPaletteByName(const std::string& name);
        std::vector<SavedPalette> getFavoritePalettes();
        SavedPalette getPaletteByID(const std::string& id);
        bool exists(const std::string& id);
        void create(SavedPalette& palette, const std::string &name, bool trim = true);
        void update(const SavedPalette &palette);
        void remove(const std::string& id);
        void setFavorite(const std::string& id);
        bool isFavorite(const std::string& id);
        void save();
        std::vector<PaletteHistoryEntry>& getHistory();
        void addHistory(const std::vector<std::vector<std::string>>& palettes);
        void clearHistory();
        void saveHistory();
    private:
        std::vector<PaletteHistoryEntry> m_history;
        bool m_historyLoaded = false;
        DataManager() {
            m_palettes = {};
        }
};