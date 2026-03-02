//
//  NitroSQLiteWindowsModule.cpp
//  react-native-nitro-sqlite — Windows React Native package implementation
//

// windows.h must come first (before any winrt/SDK headers)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <ShlObj.h>

#include "NitroSQLiteWindowsModule.h"

// Nitro core — found via the consuming app's include path
// (node_modules/react-native-nitro-modules/cpp/registry and cpp/core)
#include <HybridObjectRegistry.hpp>
#include <HybridObject.hpp>

// NitroSQLite — relative paths from package/windows/
#include "../cpp/hybridObjects/HybridNitroSQLite.hpp"
#include "../nitrogen/generated/shared/c++/HybridNitroSQLiteOnLoadSpec.hpp"

#include <stdexcept>
#include <string>

namespace margelo::nitro::rnnitrosqlite {

// ---------------------------------------------------------------------------
// Minimal Windows implementation of the NitroSQLiteOnLoad HybridObject.
// init() is called by JS once, but all setup already occurred in CreatePackage.
// ---------------------------------------------------------------------------
class HybridNitroSQLiteOnLoadWindows : public HybridNitroSQLiteOnLoadSpec {
public:
  HybridNitroSQLiteOnLoadWindows() : HybridObject(TAG) {}
  void init() override { /* setup already done in NitroSQLitePackageProvider::CreatePackage */ }
};

void NitroSQLitePackageProvider::CreatePackage(
    winrt::Microsoft::ReactNative::IReactPackageBuilder const&) noexcept {
  // 1. Set the writable documents directory where SQLite will store .db files.
  wchar_t docPathW[MAX_PATH] = {};
  if (SUCCEEDED(SHGetFolderPathW(
          nullptr, CSIDL_LOCAL_APPDATA, nullptr, SHGFP_TYPE_CURRENT, docPathW))) {
    int size = WideCharToMultiByte(
        CP_UTF8, 0, docPathW, -1, nullptr, 0, nullptr, nullptr);
    if (size > 0) {
      std::string docPath(static_cast<size_t>(size - 1), '\0');
      WideCharToMultiByte(
          CP_UTF8, 0, docPathW, -1, docPath.data(), size, nullptr, nullptr);
      HybridNitroSQLite::docPath = docPath;
    }
  }

  // 2. Register HybridObjects so NitroModules.createHybridObject() works from JS.
  //    Registration is a static operation that does not require a jsi::Runtime.
  margelo::nitro::HybridObjectRegistry::registerHybridObjectConstructor(
      "NitroSQLite",
      []() -> std::shared_ptr<margelo::nitro::HybridObject> {
        return std::make_shared<HybridNitroSQLite>();
      });

  margelo::nitro::HybridObjectRegistry::registerHybridObjectConstructor(
      "NitroSQLiteOnLoad",
      []() -> std::shared_ptr<margelo::nitro::HybridObject> {
        return std::make_shared<HybridNitroSQLiteOnLoadWindows>();
      });
}

} // namespace margelo::nitro::rnnitrosqlite
