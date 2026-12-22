import unittest

from select_iphone_simulator import select_iphone_simulator


class SelectIPhoneSimulatorTests(unittest.TestCase):
    def test_selects_an_available_iphone_from_latest_ios_runtime(self):
        data = {
            "devices": {
                "com.apple.CoreSimulator.SimRuntime.iOS-26-2": [
                    {
                        "isAvailable": True,
                        "name": "iPhone 17 Pro",
                        "udid": "old-runtime",
                    },
                ],
                "com.apple.CoreSimulator.SimRuntime.iOS-26-5": [
                    {
                        "isAvailable": True,
                        "name": "iPad Pro",
                        "udid": "tablet",
                    },
                    {
                        "isAvailable": True,
                        "name": "iPhone 17",
                        "udid": "latest-runtime",
                    },
                ],
            },
        }

        self.assertEqual(select_iphone_simulator(data), "latest-runtime")

    def test_ignores_unavailable_iphones(self):
        data = {
            "devices": {
                "com.apple.CoreSimulator.SimRuntime.iOS-26-5": [
                    {
                        "isAvailable": False,
                        "name": "iPhone 17",
                        "udid": "unavailable",
                    },
                ],
            },
        }

        with self.assertRaisesRegex(ValueError, "No available iPhone"):
            select_iphone_simulator(data)


if __name__ == "__main__":
    unittest.main()
