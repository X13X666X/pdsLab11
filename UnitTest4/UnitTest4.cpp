#include "pch.h"
#include "CppUnitTest.h"
#include "../psd11/FileName.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;


namespace UnitTest4
{
    TEST_CLASS(UnitTest4)
    {
    public:

        TEST_METHOD(TestFloydWarshall)
        {
            std::ofstream fout("test_graph.txt");
            fout << "4 5\n";
            fout << "1 2 3\n";
            fout << "2 3 2\n";
            fout << "1 3 10\n";
            fout << "3 4 1\n";
            fout << "2 4 9\n";
            fout.close();

            int n = 0, m = 0;

            int** W = createMatrix(10);
            loadGraph(W, "test_graph.txt", n, m);

            int** D = createMatrix(n);
            int** Next = createMatrix(n);

            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) {
                    D[i][j] = W[i][j];
                    Next[i][j] = -1;
                }

            floyd(D, Next, n);

            Assert::AreEqual(0, D[0][0]);
            Assert::AreEqual(3, D[0][1]);
            Assert::AreEqual(5, D[0][2]);
            Assert::AreEqual(6, D[0][3]);

            Assert::AreEqual(1, Next[0][3] != -1 ? 1 : 0);
            Assert::AreEqual(3, Next[0][2] != -1 ? 3 : 0);
        }
    };
}
