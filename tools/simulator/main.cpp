#include "ThresholdLib.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

static void save(const std::filesystem::path& path, const std::string& data)
{
    std::ofstream file(path, std::ios::binary);
    file << data;
    if (!file) throw std::runtime_error("Cannot write " + path.string());
}

int main(int argc, char** argv)
{
    try {
        const std::filesystem::path output = argc > 1 ? argv[1] : "docs/images";
        std::filesystem::create_directories(output);
        save(output / "banner.svg", R"svg(<svg xmlns="http://www.w3.org/2000/svg" width="960" height="220" viewBox="0 0 960 220" role="img" aria-labelledby="title desc">
<title id="title">ThresholdLib</title><desc id="desc">Numeric samples in. Stable ON/OFF decisions out.</desc>
<rect width="960" height="220" rx="20" fill="#0f172a"/>
<path d="M620 150 H660 V75 H700 V150 H740 V75 H780 V150 H820 V75 H880" fill="none" stroke="#2dd4bf" stroke-width="6"/>
<path d="M620 105 H895" stroke="#fb923c" stroke-width="2" stroke-dasharray="7 6"/>
<text x="44" y="78" fill="#f8fafc" font-family="sans-serif" font-size="44" font-weight="700">ThresholdLib</text>
<text x="46" y="118" fill="#cbd5e1" font-family="sans-serif" font-size="21">Numeric samples in. Stable ON/OFF decisions out.</text>
<text x="46" y="173" fill="#5eead4" font-family="sans-serif" font-size="16">ONE SETPOINT / HYSTERESIS / EDGE CALLBACKS</text>
</svg>
)svg");
        const int samples[] = {20, 30, 45, 51, 48, 53, 49, 56, 61, 58, 52, 48, 54, 46, 41, 39,
                               44, 49, 52, 47, 57, 64, 72, 81, 75, 67, 59, 51, 48, 52, 43, 38, 32, 24};
        const int count = static_cast<int>(sizeof(samples) / sizeof(samples[0]));
        Threshold<int> single(50);
        Threshold<int> hysteresis(40, 60);
        std::vector<bool> statesSingle, statesHysteresis;
        std::ostringstream csv;
        csv << "sample,input,single,hysteresis\n";
        for (int i = 0; i < count; ++i) {
            statesSingle.push_back(single.AddValue(samples[i]));
            statesHysteresis.push_back(hysteresis.AddValue(samples[i]));
            csv << i << ',' << samples[i] << ',' << statesSingle.back() << ',' << statesHysteresis.back() << '\n';
        }
        save(output / "trace.csv", csv.str());
        const auto x = [count](int i) { return 100 + i * 800 / (count - 1); };
        const auto y = [](int v) { return 320 - v * 2; };
        std::ostringstream svg;
        svg << R"svg(<svg xmlns="http://www.w3.org/2000/svg" width="960" height="560" viewBox="0 0 960 560" role="img" aria-labelledby="title desc">
<title id="title">One setpoint versus hysteresis</title><desc id="desc">The same samples are passed through Threshold with a setpoint of 50 and with a band from 40 to 60. The two lower traces show the actual library output.</desc>
<rect width="960" height="560" rx="18" fill="#0f172a"/>
<g font-family="sans-serif" fill="#e2e8f0">
<text x="36" y="45" font-size="26" font-weight="700">One setpoint versus hysteresis</text>
<text x="36" y="74" font-size="15" fill="#94a3b8">Same input. Actual library output. Equality keeps the previous state.</text>
)svg";
        for (int v = 0; v <= 100; v += 20) {
            svg << "<path d=\"M100 " << y(v) << " H900\" stroke=\"#334155\"/>\n";
            svg << "<text x=\"62\" y=\"" << y(v) + 5 << "\" font-size=\"13\">" << v << "</text>\n";
        }
        svg << "<path d=\"M100 " << y(60) << " H900 M100 " << y(40)
            << " H900\" stroke=\"#2dd4bf\" stroke-width=\"2\" stroke-dasharray=\"7 6\"/>\n";
        svg << "<path d=\"M100 " << y(50) << " H900\" stroke=\"#fb923c\" stroke-width=\"2\" stroke-dasharray=\"3 5\"/>\n";
        svg << "<polyline fill=\"none\" stroke=\"#c4b5fd\" stroke-width=\"3\" points=\"";
        for (int i = 0; i < count; ++i) svg << x(i) << ',' << y(samples[i]) << ' ';
        svg << "\"/>\n";
        svg << "<text x=\"100\" y=\"351\" font-size=\"14\" fill=\"#c4b5fd\">Input</text>"
            << "<text x=\"240\" y=\"351\" font-size=\"14\" fill=\"#fb923c\">Single: 50</text>"
            << "<text x=\"440\" y=\"351\" font-size=\"14\" fill=\"#2dd4bf\">Hysteresis: 40 / 60</text>\n";
        for (int row = 0; row < 2; ++row) {
            const auto& states = row == 0 ? statesSingle : statesHysteresis;
            const int base = 425 + row * 95;
            svg << "<text x=\"36\" y=\"" << base - 45 << "\" font-size=\"15\">"
                << (row == 0 ? "Single setpoint" : "Hysteresis") << "</text>\n";
            svg << "<text x=\"62\" y=\"" << base - 25 << "\" font-size=\"12\">ON</text>"
                << "<text x=\"58\" y=\"" << base + 5 << "\" font-size=\"12\">OFF</text>\n";
            svg << "<path d=\"M" << x(0) << ' ' << base - (states[0] ? 30 : 0);
            for (int i = 1; i < count; ++i)
                svg << " H" << x(i) << " V" << base - (states[i] ? 30 : 0);
            svg << "\" fill=\"none\" stroke=\"" << (row == 0 ? "#fb923c" : "#2dd4bf")
                << "\" stroke-width=\"3\"/>\n";
        }
        svg << "</g></svg>\n";
        save(output / "hysteresis.svg", svg.str());
        std::cout << "Generated banner.svg, hysteresis.svg, and trace.csv in " << output << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
