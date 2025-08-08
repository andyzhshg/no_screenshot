#include "no_screenshot_plugin.h"

// This must be included before many other Windows headers.
#include <windows.h>

// For getPlatformVersion; remove unless needed for your plugin implementation.
#include <VersionHelpers.h>

#include <flutter/method_channel.h>
#include <flutter/plugin_registrar_windows.h>
#include <flutter/standard_method_codec.h>

#include <memory>
#include <sstream>

namespace no_screenshot {

// static
void NoScreenshotPlugin::RegisterWithRegistrar(
    flutter::PluginRegistrarWindows *registrar) {
  auto channel =
      std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
          registrar->messenger(), "com.flutterplaza.no_screenshot_methods",
          &flutter::StandardMethodCodec::GetInstance());

  auto plugin = std::make_unique<NoScreenshotPlugin>();

  channel->SetMethodCallHandler(
      [plugin_pointer = plugin.get()](const auto &call, auto result) {
        plugin_pointer->HandleMethodCall(call, std::move(result));
      });

  registrar->AddPlugin(std::move(plugin));
}

NoScreenshotPlugin::NoScreenshotPlugin() {}

NoScreenshotPlugin::~NoScreenshotPlugin() {}

void NoScreenshotPlugin::HandleMethodCall(
    const flutter::MethodCall<flutter::EncodableValue> &method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
  std::cout << ">>>>>>method_call.method_name(): " << method_call.method_name() << std::endl;
  if (method_call.method_name().compare("getPlatformVersion") == 0) {
    std::ostringstream version_stream;
    version_stream << "Windows ";
    if (IsWindows10OrGreater()) {
      version_stream << "10+";
    } else if (IsWindows8OrGreater()) {
      version_stream << "8";
    } else if (IsWindows7OrGreater()) {
      version_stream << "7";
    }
    result->Success(flutter::EncodableValue(version_stream.str()));
  } else if (method_call.method_name().compare("screenshotOff") == 0) {
    auto hwnd = GetAncestor(GetActiveWindow(), GA_ROOT);
    SetWindowDisplayAffinity(hwnd, WDA_MONITOR);
    result->Success(flutter::EncodableValue(true));
  } else if (method_call.method_name().compare("screenshotOn") == 0) {
    auto hwnd = GetAncestor(GetActiveWindow(), GA_ROOT);
    SetWindowDisplayAffinity(hwnd, WDA_NONE);
    result->Success(flutter::EncodableValue(true));
  } else {
    result->NotImplemented();
  }
}

}  // namespace no_screenshot
