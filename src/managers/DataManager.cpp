#include "DataManager.hpp"
#include "../network/HueMintService.hpp"
#include "../managers/SettingsManager.hpp"
#include "../utils/Formatters.hpp"

void DataManager::create(SavedPalette& palette, const std::string &name, bool trim) {

  // keep an existing stable id (history / pool palettes); only brand new palettes get one
  if (palette.id.empty()) {
    palette.id = random::generateUUID();
  }
  palette.name = name;

  SavedPalette copy = palette;
  
  // if the palette has more colors than the current setting, trim it to avoid saving unnecessary colors
  if (trim && SettingsManager::get().getRequest().num_colors < palette.colors.size()) {
    copy.colors.resize(SettingsManager::get().getRequest().num_colors);
  }

  auto &palettes = load();
  palettes.push_back(copy);
  save();
}

void DataManager::update(const SavedPalette &palette) {
  auto &palettes = load();
  auto it = std::find_if(
      palettes.begin(), palettes.end(),
      [&palette](const SavedPalette &p) { return p.id == palette.id; });

  if (it != palettes.end()) {
    *it = palette;
    save();
  }
}

void DataManager::save() 
{ 
    Mod::get()->setSavedValue("palettes", m_palettes); 
}

std::vector<SavedPalette> &DataManager::load() 
{
  if (m_palettes.empty()) {
    m_palettes = Mod::get()->getSavedValue<std::vector<SavedPalette>>("palettes");
  }

  return m_palettes;
}

void DataManager::remove(const std::string &id) 
{
  auto &palettes = load();
  auto it = std::find_if(palettes.begin(), palettes.end(),
                         [&id](const SavedPalette &p) { return p.id == id; });

  if (it != palettes.end()) {
    palettes.erase(it);
    save();
  }

  //if the palette was loaded, unload it from the pool
  if (SettingsManager::get().isLoaded(id)) {
    SettingsManager::get().removePalette(id);
  }
}

void DataManager::setFavorite(const std::string &id) 
{
  auto &palettes = load();
  auto it = std::find_if(palettes.begin(), palettes.end(),
                         [&id](const SavedPalette &p) { return p.id == id; });

  if (it != palettes.end()) {
    it->isFavorite = !it->isFavorite;
    save();
  }
}

bool DataManager::isFavorite(const std::string &id) 
{
  auto &palettes = load();
  auto it = std::find_if(palettes.begin(), palettes.end(),
                         [&id](const SavedPalette &p) { return p.id == id; });

  return it != palettes.end() && it->isFavorite;
}

std::vector<SavedPalette> DataManager::getPaletteByName(const std::string& name)
{
    auto& palettes = load();
    std::vector<SavedPalette> result;

    std::string nameLower = utils::string::toLower(name);
    std::copy_if(palettes.begin(), palettes.end(), std::back_inserter(result),
        [&nameLower](const SavedPalette& p) {
            std::string paletteLower = p.name;
            std::transform(paletteLower.begin(), paletteLower.end(), paletteLower.begin(), ::tolower);
            return paletteLower.find(nameLower) != std::string::npos;
        });

    return result;
}

std::vector<SavedPalette> DataManager::getFavoritePalettes() 
{
  auto &palettes = load();
  std::vector<SavedPalette> result;

  std::copy_if(palettes.begin(), palettes.end(), std::back_inserter(result),
               [](const SavedPalette &p) { return p.isFavorite; });

  return result;
}

SavedPalette DataManager::getPaletteByID(const std::string &id)
{
    auto &palettes = load();
    auto it = std::find_if(
      palettes.begin(), palettes.end(), [&id](const SavedPalette &p) { 
        return p.id == id; 
      }
    );

    if (it != palettes.end()) {
        return *it;
    }
    return SavedPalette();
}

bool DataManager::exists(const std::string &id)
{
    if (id.empty()) return false;

    auto &palettes = load();
    return std::any_of(palettes.begin(), palettes.end(),
                       [&id](const SavedPalette &p) { return p.id == id; });
}

std::vector<PaletteHistoryEntry>& DataManager::getHistory()
{
    if (!m_historyLoaded) {
        m_historyLoaded = true;
        m_history = Mod::get()->getSavedValue<std::vector<PaletteHistoryEntry>>("paletteHistory");
    }

    return m_history;
}

void DataManager::addHistory(const std::vector<std::vector<std::string>>& palettes)
{
    if (palettes.empty()) return;

    int64_t createdAt = getCurrentTimestamp();
    std::vector<PaletteHistoryEntry> entries;
    entries.reserve(palettes.size());

    for (const auto& colors : palettes) {
        entries.push_back(PaletteHistoryEntry{random::generateUUID(), colors, createdAt});
    }

    // newest first
    auto& history = getHistory();
    history.insert(history.begin(), entries.begin(), entries.end());
    if (history.size() > MAX_HISTORY) {
        history.resize(MAX_HISTORY);
    }

    saveHistory();
}

void DataManager::clearHistory()
{
    m_historyLoaded = true;
    m_history.clear();
    saveHistory();
}

void DataManager::saveHistory()
{
    Mod::get()->setSavedValue("paletteHistory", m_history);
}
