#pragma once
#ifndef DSCC_LATEX_HELPERS_HXX
#define DSCC_LATEX_HELPERS_HXX

#include "string"
#include "filesystem"
#include "iostream"
#include "fstream"

namespace dscc::latex {

    inline
    void
    writeLatex(
            std::string const &filename,
            std::filesystem::path const &path,
            std::string const &xAxisLabel,
            std::string const &xKey,
            bool log_y = false,
            bool log_x = false
    ) {
        std::ofstream ss;
        ss.open(path);

        ss << "\\documentclass{standalone}\n"
              "\\usepackage{tikz}\n"
              "\\usepackage{pgfplots}\n"
              "\\usepackage{pgfplotstable}\n"
              "\\usepgfplotslibrary{groupplots}\n"
              "\\pgfplotsset{compat=newest}\n"
              "\\pgfplotstableset{\n"
              "col sep=comma\n"
              "}\n"
              "\n"
              "\\pgfplotsset{every axis/.style={\n"
              "\t\terror bars/y dir=both,\n"
              "\t\terror bars/y explicit\n"
              "\t}\t\n"
              "}";

        ss << "\\begin{document}\n"
              "    \\begin{tikzpicture}\n"
              "        \\begin{groupplot}[group style={group size= 2 by 2, horizontal sep=1.5cm}, height=5cm, width=5cm]\n"
              "        \t\n"
              "        \t\\nextgroupplot[\n"
              "        \tylabel={Nodes [\\%]},\n"
              "        \txlabel=" << xAxisLabel << ",\n"
                                                   "        \tymin=0,\n"
                                                   "        \tymax=1\n"
                                                   "        \t]\n"
                                                   "        \t\\addplot[\n"
                                                   "        \tonly marks,\n"
                                                   "        \tmark=*,\n"
                                                   "        \tmark size=1pt\n"
                                                   "        \t] table[\n"
                                                   "        \t\tx expr=\\thisrow{" << xKey << "}, \n"
                                                                                              "        \t\ty expr=\\thisrow{medianEliminatedNodes},\n"
                                                                                              "        \t\ty error minus expr=\\thisrow{medianEliminatedNodes} - \\thisrow{q25EliminatedNodes},\n"
                                                                                              "        \t\ty error plus expr=\\thisrow{q75EliminatedNodes} - \\thisrow{medianEliminatedNodes} \n"
                                                                                              "       \t\t] {"
           << filename << "};\n"
                          "        \t\n"
                          "        \t\\nextgroupplot[\n"
                          "        \t\tylabel={Variables [\\%]},\n"
                          "        \txlabel=" << xAxisLabel << ",\n"
                                                               "        \t\tymin=0,\n"
                                                               "        \t\tymax=1\n"
                                                               "        \t]\n"
                                                               "        \t\\addplot[\n"
                                                               "        \tonly marks,\n"
                                                               "        \tmark=*,\n"
                                                               "        \tmark size=1pt\n"
                                                               "        \t] table[\n"
                                                               "        \t\tx expr=\\thisrow{" << xKey << "}, \n"
                                                                                                          "        \t\ty expr=\\thisrow{medianEliminatedVariables},\n"
                                                                                                          "        \t\ty error minus expr=\\thisrow{medianEliminatedVariables} - \\thisrow{q25EliminatedVariables},\n"
                                                                                                          "        \t\ty error plus expr=\\thisrow{q75EliminatedVariables} - \\thisrow{medianEliminatedVariables} \n"
                                                                                                          "       \t\t] {"
           << filename << "};\n"
                          "        \t\n"
                          "       \t\t\\nextgroupplot[\n"
                          "        \tylabel={Triangles [\\%]},\n"
                          "        \txlabel=" << xAxisLabel << ",\n"
                                                               "        \tymin=0,\n"
                                                               "        \tymax=1\n"
                                                               "        \t]\n"
                                                               "        \t\\addplot[\n"
                                                               "        \tonly marks,\n"
                                                               "        \tmark=*,\n"
                                                               "        \tmark size=1pt\n"
                                                               "        \t] table[\n"
                                                               "        \t\tx expr=\\thisrow{" << xKey << "}, \n"
                                                                                                          "        \t\ty expr=\\thisrow{medianEliminatedTriangles},\n"
                                                                                                          "        \t\ty error minus expr=\\thisrow{medianEliminatedTriangles} - \\thisrow{q25EliminatedTriangles},\n"
                                                                                                          "        \t\ty error plus expr=\\thisrow{q75EliminatedTriangles} - \\thisrow{medianEliminatedTriangles} \n"
                                                                                                          "       \t\t] {"
           << filename << "};\n"
                          "        \t\n"
                          "        \t\\nextgroupplot[\n";
        if (log_y) {
            ss << "        \tymode=log,\n";
        }
        if (log_x) {
            ss << "        \txmode=log,\n";
        }

        ss << "        \tylabel={Runtime [s]},\n"
              "        \txlabel=" << xAxisLabel << ",\n"
                                                   "        \tymin=0\n"
                                                   "        \t]\n"
                                                   "        \t\\addplot[\n"
                                                   "        \tonly marks,\n"
                                                   "        \tmark=*,\n"
                                                   "        \tmark size=1pt\n"
                                                   "        \t] table[\n"
                                                   "        \t\tx expr=\\thisrow{" << xKey << "}, \n"
                                                                                              "        \t\ty expr=\\thisrow{medianDuration} / 1e9,\n"
                                                                                              "        \t\ty error minus expr=(\\thisrow{medianDuration} - \\thisrow{q25Duration}) / 1e9,\n"
                                                                                              "        \t\ty error plus expr=(\\thisrow{q75Duration} - \\thisrow{medianDuration})  / 1e9\n"
                                                                                              "       \t\t] {"
           << filename << "};\n"
                          "        \t\n"
                          "        \t\n"
                          "     \t\\end{groupplot}\n"
                          "    \\end{tikzpicture}\n"
                          "\\end{document}";

        ss.close();
    }
}

#endif //DSCC_LATEX_HELPERS_HXX
