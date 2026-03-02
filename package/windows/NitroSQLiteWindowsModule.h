//
//  NitroSQLiteWindowsModule.h
//  react-native-nitro-sqlite — Windows React Native package entry point
//
//  Registers the react-native-nitro-sqlite HybridObjects so that
//  NitroModules.createHybridObject('NitroSQLite') works from JS.
//

#pragma once

// Must include windows.h before any WinRT or Windows SDK headers
// to ensure _WIN64/_WIN32 target architecture macros are defined.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <winrt/Microsoft.ReactNative.h>

namespace margelo::nitro::rnnitrosqlite {

/**
 * IReactPackageProvider for react-native-nitro-sqlite on Windows.
 *
 * This provider:
 *   1. Sets the SQLite documents directory (FOLDERID_LocalAppData).
 *   2. Registers "NitroSQLite" and "NitroSQLiteOnLoad" in HybridObjectRegistry.
 *
 * Append winrt::make<NitroSQLitePackageProvider>() to your app's PackageProviders
 * AFTER the NitroPackageProvider from react-native-nitro-modules.
 */
struct NitroSQLitePackageProvider
    : winrt::implements<NitroSQLitePackageProvider,
                        winrt::Microsoft::ReactNative::IReactPackageProvider> {
  void CreatePackage(
      winrt::Microsoft::ReactNative::IReactPackageBuilder const&
          packageBuilder) noexcept;
};

} // namespace margelo::nitro::rnnitrosqlite
