#include <cxxtest/TestSuite.h>
#include "../headers/basis.h"

class testBasis : public CxxTest::TestSuite
{
    public:

    void testBasisBuild(void)
    {
        Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);
        TS_ASSERT_EQUALS(basis.mMax, 14);
        arma::ivec nMax = {7, 7, 6, 6, 5, 5, 4, 4, 3, 3, 2, 2, 1, 1};
        TS_ASSERT((basis.nMax - nMax).is_zero());
        arma::imat n_zMax = {{18, 15, 13, 10, 7, 5, 2},
                            {16, 14, 11,  9, 6, 3, 1},
                            {15, 13, 10,  7, 5, 2, 0},
                            {14, 11,  9,  6, 3, 1, 0},
                            {13, 10,  7,  5, 2, 0, 0},
                            {11,  9,  6,  3, 1, 0, 0},
                            {10,  7,  5,  2, 0, 0, 0},
                            { 9,  6,  3,  1, 0, 0, 0},
                            { 7,  5,  2,  0, 0, 0, 0},
                            { 6,  3,  1,  0, 0, 0, 0},
                            { 5,  2,  0,  0, 0, 0, 0},
                            { 3,  1,  0,  0, 0, 0, 0},
                            { 2,  0,  0,  0, 0, 0, 0},
                            { 1,  0,  0,  0, 0, 0, 0}};
        // check if matrices are equal
        TS_ASSERT((basis.n_zMax - n_zMax).is_zero());
    }

    void testFunctionZ(void)
    {
        Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);
        arma::vec z = {-10.1, -8.4, -1.0, 0.0, 0.1, 4.3, 9.2, 13.7};
        arma::vec res00 = { 7.64546544834383e-04,
                            5.44886272162148e-03,
                            4.19492564268520e-01,
                            4.46522724110539e-01,
                            4.46243982300708e-01,
                            1.40736821086932e-01,
                            2.26186220733178e-03,
                            3.62929640195959e-06};
        TS_ASSERT_DELTA(arma::norm(basis.zPart(z, 0) - res00), 0.0, 1e-15);
        arma::vec res15 = {-9.48674551049192e-02,
                        -1.40338701953237e-03,
                            1.85620628040096e-01,
                        -0.00000000000000e+00,
                        -3.93028470685214e-02,
                        -1.79526868763440e-01,
                            2.15604096600475e-01,
                            2.44977220882127e-01};
        TS_ASSERT_DELTA(arma::norm(basis.zPart(z, 15) - res15), 0.0, 1e-15);
    }

    void testFunctionR(void)
    {
        Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);
        arma::vec r = {3.1, 2.3, 1.0, 0.0, 0.1, 4.3, 9.2, 13.7};
        arma::vec res00 = { 8.08521235111303e-02,
                            1.43887615825118e-01,
                            2.55045100912706e-01,
                            2.91450097294984e-01,
                            2.91061479407116e-01,
                            2.47240792330589e-02,
                            3.63004153921473e-06,
                            3.87659726026123e-12};
        TS_ASSERT_DELTA(arma::norm(basis.rPart(r, 0, 0) - res00), 0.0, 1e-15);
        arma::vec res82 = { 5.87858442372438e-02,
                            1.35240488413384e-02,
                            4.06810074575519e-05,
                            0.00000000000000e+00,
                            4.92817669085478e-13,
                            8.52011998934850e-02,
                            5.20525909328609e-02,
                            1.44615166152252e-05};
        TS_ASSERT_DELTA(arma::norm(basis.rPart(r, 8, 2) - res82), 0.0, 1e-15);
    }

    void testRho()
    {
        Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);
        double res, res1, res2, res3;

        // Test m-diagonale
        res = basis.rho(1, 3, 7, 2, 0, 14);
        TS_ASSERT_DELTA(res, 0.0, 1e-15);

        // Test symétrie
        res1 = basis.rho(1, 3, 7, 1, 0, 14);
        res2 = basis.rho(1, 0, 14, 1, 3, 7);
        TS_ASSERT_DELTA(res1 - res2, 0.0, 1e-15);

        // Test sur deux valeurs aux hasard connues :
        res1 = basis.rho(0, 0, 0, 0, 0, 0);
        res2 = basis.rho(1, 0, 1, 1, 0, 3);
        res3 = basis.rho(2, 1, 1, 2, 1, 1);
        TS_ASSERT_DELTA(res1, 3.98817902338093e+00, 1e-15);
        TS_ASSERT_DELTA(res2, 1.67951036243684e-01, 1e-15);
        TS_ASSERT_DELTA(res3, 4.26472429600164e+00, 1e-15);

    }

    void testBasisFunc()
    {
        Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);

        arma::vec r = {3.1, 2.3, 1.0, 0.0, 0.1, 4.3, 9.2, 13.7};
        arma::vec z = {-10.1, -8.4, -1.0, 0.0, 0.1, 4.3, 9.2, 13.7};

        arma::vec rRes = basis.rPart(r, 8, 2);
        arma::vec zRes = basis.zPart(z, 15);

        arma::mat basisFuncRes = basis.basisFunc(8, 2, 15, z, r);

        TS_ASSERT_DELTA(basisFuncRes(0,0), rRes(0)*zRes(0), 1e-15);
        TS_ASSERT_DELTA(basisFuncRes(7,7), rRes(7)*zRes(7), 1e-15);
        TS_ASSERT_DELTA(basisFuncRes(4,6), rRes(4)*zRes(6), 1e-15);
        TS_ASSERT_DELTA(basisFuncRes(3,0), rRes(3)*zRes(0), 1e-15);
    }

    void testDensity()
    {
        Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);

        int nbR = 21;
        int nbZ = nbR;

        arma::vec zVals(nbZ);
        arma::vec rVals(nbR);

        for (int i = 0 ; i < nbR ; i++)
        {
            zVals(i) = i - nbZ / 2;
            rVals(i) = i - nbR / 2;
        }

        arma::wall_clock wclock;

        wclock.tic();

        arma::mat expected = arma::zeros(nbR, nbZ); // number of points on r- and z- axes
        for (int m = 0; m < basis.mMax; m++)
        {
            for (int n = 0; n < basis.nMax(m); n++)
            {
                for (int n_z = 0; n_z < basis.n_zMax(m, n); n_z++)
                {
                    for (int mp = 0; mp < basis.mMax; mp++)
                    {
                        for (int np = 0; np < basis.nMax(mp); np++)
                        {
                            for (int n_zp = 0; n_zp < basis.n_zMax(mp, np); n_zp++)
                            {
                                arma::mat funcA = basis.basisFunc( m,  n,  n_z, zVals, rVals);
                                arma::mat funcB = basis.basisFunc(mp, np, n_zp, zVals, rVals);
                                expected += funcA % funcB * basis.rho(m, n, n_z, mp, np, n_zp); // mat += mat % mat * double
                            }
                        }
                    }
                }
            }
        }

        double length_naive = wclock.toc();

        TS_TRACE(std::format("total time (naive algorithm): {} [s]", length_naive));

        wclock.tic();

        arma::mat result = basis.density(zVals, rVals);

        double length_optimised = wclock.toc();

        TS_TRACE(std::format("total time (optimised algorithm): {} [s]", length_optimised));

        TS_TRACE(std::format("speed-up: {}", length_naive / length_optimised));

        TS_ASSERT_DELTA(arma::norm(expected - result), 0.0, 1e-10);
    }
};