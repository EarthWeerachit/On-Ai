# OR AI Creator - Graphic Design Agent V1.0.0

This repository contains the C++20 core for
`OR-AI-ARTISTS-GD-CDCI-001`. It validates briefs and asset rights, builds a
versioned mock prompt manifest, and invokes only a deterministic mock renderer.

The implementation does not call an external model, export production image
formats, publish assets, or calculate a production artifact digest.

## Build

Requirements:

- CMake 3.25+
- A C++20 compiler
- Ninja
- GoogleTest 1.14+

```bash
cmake --preset release
cmake --build --preset release --parallel
ctest --preset release
```

For a debug build with assertions and debug symbols:

```bash
cmake --preset debug
cmake --build --preset debug --parallel
ctest --preset debug
```

## iOS app and delivery

The SwiftUI app lives in `ios/` and calls the existing C++ core through an
Objective-C++ bridge. Xcode projects are generated from `ios/project.yml` with
[XcodeGen](https://github.com/yonaskolb/XcodeGen):

```bash
brew install xcodegen
cd ios
xcodegen generate --spec project.yml
SIMULATOR_ID="$(python3 scripts/select_iphone_simulator.py)"
xcodebuild \
  -project OrAIAgent.xcodeproj \
  -scheme OrAIAgent \
  -destination "platform=iOS Simulator,id=$SIMULATOR_ID" \
  CODE_SIGNING_ALLOWED=NO \
  test
```

`.github/workflows/ios-ci.yml` runs the simulator build and XCTest smoke test on
pull requests to `main` or `build/graphic-design-agent`, and pushes to those
branches. `.github/workflows/ios-testflight.yml`
archives and uploads only for `ios-vMAJOR.MINOR.PATCH` tags and uses the
`testflight` GitHub Environment. Configure required reviewers on that environment
in repository settings to make approval mandatory. App Review and production
release remain manual in App Store Connect.

Before creating a release tag, replace the example bundle identifier in
`ios/project.yml` and configure the `testflight` environment with:

- Variables: `IOS_BUNDLE_IDENTIFIER`, `IOS_TEAM_ID`
- Secrets: `IOS_DISTRIBUTION_CERTIFICATE_P12_BASE64`,
  `IOS_DISTRIBUTION_CERTIFICATE_PASSWORD`, `IOS_PROVISIONING_PROFILE_BASE64`,
  `IOS_KEYCHAIN_PASSWORD`, `APP_STORE_CONNECT_API_KEY_ID`,
  `APP_STORE_CONNECT_ISSUER_ID`, `APP_STORE_CONNECT_API_PRIVATE_KEY`

The provisioning profile and distribution certificate must match the configured
bundle ID and Apple Developer team, and an App Store Connect app record must
already exist for that bundle ID. Store the App Store Connect API private key
only as a GitHub Environment secret; never commit signing material. The
`com.example.oriaiagent` bundle ID is a development placeholder and the
TestFlight workflow rejects it.
