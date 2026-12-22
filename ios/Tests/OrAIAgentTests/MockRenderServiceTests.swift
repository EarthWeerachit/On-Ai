import XCTest
@testable import OrAIAgent

final class MockRenderServiceTests: XCTestCase {
    func testReturnsMockReceiptFromCppCore() {
        let receipt = MockRenderService().mockReceipt(jobID: "ios-unit-test")

        XCTAssertEqual(receipt, "mock-receipt:ios-unit-test")
    }
}
