#ifndef FLUTTER_PLUGIN_NO_SCREENSHOT_PLUGIN_H_
#define FLUTTER_PLUGIN_NO_SCREENSHOT_PLUGIN_H_

#include <flutter/method_channel.h>
#include <flutter/plugin_registrar_windows.h>

#include <memory>

namespace no_screenshot {

class NoScreenshotPlugin : public flutter::Plugin {
 public:
  static void RegisterWithRegistrar(flutter::PluginRegistrarWindows *registrar);

  NoScreenshotPlugin();

  virtual ~NoScreenshotPlugin();

  // Disallow copy and assign.
  NoScreenshotPlugin(const NoScreenshotPlugin&) = delete;
  NoScreenshotPlugin& operator=(const NoScreenshotPlugin&) = delete;

  // Called when a method is called on this plugin's channel from Dart.
  void HandleMethodCall(
      const flutter::MethodCall<flutter::EncodableValue> &method_call,
      std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
};

}  // namespace no_screenshot

#endif  // FLUTTER_PLUGIN_NO_SCREENSHOT_PLUGIN_H_
