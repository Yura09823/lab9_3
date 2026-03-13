#include "pch.h"
#include "CppUnitTest.h"
#include "../lab9_3/lab9_3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace LabTests
{
	TEST_CLASS(PhoneDirectoryTests)
	{
	public:

		TEST_METHOD(TestFindByPhone_Existing)
		{
			const int N = 2;
			PhoneRecord records[N] = {
				{ "11", 101, {"Іванов", "Петров"}, 2 },
				{ "22", 202, {"Сидоров"}, 1 }
			};

			int result = FindByPhone(records, N, "22");

			Assert::AreEqual(1, result);
		}

		TEST_METHOD(TestFindByRoom_Existing)
		{
			const int N = 2;
			PhoneRecord records[N] = {
				{ "11", 101, {"Іванов"}, 1 },
				{ "22", 202, {"Петров"}, 1 }
			};

			int result = FindByRoom(records, N, 101);

			Assert::AreEqual(0, result);
		}

		TEST_METHOD(TestFindByLastName_Existing)
		{
			const int N = 2;
			int empIndex = -1;
			PhoneRecord records[N] = {
				{ "11", 101, {"Іванов", "Петров"}, 2 },
				{ "22", 202, {"Сидоров"}, 1 }
			};

			int recordIndex = FindByLastName(records, N, "Сидоров", empIndex);

			Assert::AreEqual(1, recordIndex);
			Assert::AreEqual(0, empIndex);
		}

		TEST_METHOD(TestSearch_NotExisting)
		{
			const int N = 1;
			PhoneRecord records[N] = {
				{ "11", 101, {"Іванов"}, 1 }
			};

			int result = FindByPhone(records, N, "99");

			Assert::AreEqual(-1, result);
		}
	};
}