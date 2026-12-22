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
xcodebuild \
  -project OrAIAgent.xcodeproj \
  -scheme OrAIAgent \
  -configuration Debug \
  -sdk iphoneos \
  -destination 'generic/platform=iOS' \
  CODE_SIGNING_ALLOWED=NO \
  build-for-testing
```

`.github/workflows/ios-ci.yml` builds the app and XCTest bundle for generic iOS
devices on pull requests and pushes to `main` or `build/graphic-design-agent`.
`.github/workflows/ios-testflight.yml` archives and uploads only for
`ios-vMAJOR.MINOR.PATCH` tags and uses the `testflight` GitHub Environment.
Configure required reviewers on that environment in repository settings to
make approval mandatory. App Review and production release remain manual in App
Store Connect.

Generic device builds compile the XCTest bundle but do not execute tests on a
phone. The TestFlight build can be installed on an iPhone 11 Pro when the app
bundle ID, signing profile, and iOS deployment target are compatible; actual
device runtime validation must be done on a physical device.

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

`Deployment_config.env.example` is a local metadata template only. Copy it to
`Deployment_config.env` if needed for local configuration; that real file is
git-ignored. The GitHub Actions release workflow reads variables and secrets
from the `testflight` Environment, not from either local file.
