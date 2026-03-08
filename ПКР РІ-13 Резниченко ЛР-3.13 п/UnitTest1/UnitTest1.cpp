#include "pch.h"
#include "CppUnitTest.h"
#include "../ПКР РІ-13 Резниченко ЛР-3.13 п/ПКР РІ-13 Резниченко ЛР-3.13 п.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			// Arrange
			TreeNode* root = new TreeNode();
			string pName = "Bread";
			string sName = "Silpo";
			double costValue = 25.50;

			// Act
			insertProduct(root, pName, sName, costValue);
			Price* result = searchProduct(root, pName);

			// Assert
			Assert::IsNotNull(result);
			Assert::AreEqual(sName, result->shopName);
			Assert::AreEqual(costValue, result->cost);

			// Cleanup
			clearTree(root);
		}
	};
}
