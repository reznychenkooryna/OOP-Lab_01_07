#include "pch.h"
#include "CppUnitTest.h"
#include "../ООП_РІ-13_Резниченко_ЛР-1.7/Date.h"
#include "../ООП_РІ-13_Резниченко_ЛР-1.7/Goods.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			// Тест обчислення вартості товару
			Goods item;
			Date d;
			d.Init(2025, 1, 1);

			// Назва, Дата, Ціна (150.5), Кількість (10), Накладна
			item.Init("TestItem", d, 150.5, 10, "12345");

			double expected = 1505.0;
			double actual = item.calculateTotalValue();

			// Перевірка з точністю до 0.001
			Assert::AreEqual(expected, actual, 0.001);
		}
	};
}
