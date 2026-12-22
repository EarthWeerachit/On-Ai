import SwiftUI

struct ContentView: View {
    @State private var receipt = "No mock job has run yet."
    private let service = MockRenderService()

    var body: some View {
        VStack(spacing: 20) {
            Image(systemName: "scribble.variable")
                .font(.system(size: 48))
                .foregroundStyle(.tint)

            Text("Or AI Agent")
                .font(.largeTitle.bold())

            Text("Graphic design planning with the local C++ core.")
                .multilineTextAlignment(.center)
                .foregroundStyle(.secondary)

            Button("Run mock design check") {
                receipt = service.mockReceipt(jobID: "ios-preview")
                    ?? "The mock design check failed."
            }
            .buttonStyle(.borderedProminent)

            Text(receipt)
                .font(.footnote.monospaced())
                .accessibilityIdentifier("mock-receipt")

            Text("Mock receipts are test fixtures, not generated images.")
                .font(.caption)
                .foregroundStyle(.secondary)
                .multilineTextAlignment(.center)
        }
        .padding(32)
    }
}

final class MockRenderService {
    func mockReceipt(jobID: String) -> String? {
        OrCreatorBridge().mockReceipt(jobID)
    }
}
