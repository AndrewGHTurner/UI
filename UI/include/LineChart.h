#ifndef LINE_CHART_H
#define LINE_CHART_H

#include "UI_DLL_Interface.h"
#include "memory"
#include "treeClasses/Branch.h"

namespace internal {
	class UI_API LineChart : public Branch {
	public:
		LineChart();
		~LineChart() = default;
		void calcPositions() override;
		void preDraw() override;

		LineChart& setYLow(float yLow);
		LineChart& setYHigh(float yHigh);
		LineChart& setXLow(float xLow);
		LineChart& setXHigh(float xHigh);
		LineChart& setTitle(string title);

	private:
		VertexArray lineVertices;
		Color lineColour = Color::Red;
		Color backgroundColour = Color::Black;
		int margin = 70;
		int pixelsBetweenNumbers = 60;
		float yHigh = 100.0f;
		float yLow = 0.0f;
		float xHigh = 100.0f;
		float xLow = 0.0f;
	};

}

using LineChartPtr = std::unique_ptr<class internal::LineChart>;

LineChartPtr UI_API LineChart();

#endif