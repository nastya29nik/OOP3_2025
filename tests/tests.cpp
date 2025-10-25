#include "gtest/gtest.h"

#include "exception.h"
#include "rectangle.h"
#include "square.h"
#include "triangle.h"
#include "vector.h"

using namespace figure;
using vector::Vector;

TEST(FigureTest, ValidCreationAndProperties) {
    Rectangle r({0,0}, {3,0}, {3,2}, {0,2});
    ASSERT_NEAR(r.Area(), 6.0, 1e-9);
    Point center_r = r.Center();
    ASSERT_NEAR(center_r.x, 1.5, 1e-9);
    ASSERT_NEAR(center_r.y, 1.0, 1e-9);

    Square s({0,0}, {2,0}, {2,2}, {0,2});
    ASSERT_NEAR(s.Area(), 4.0, 1e-9);
    Point center_s = s.Center();
    ASSERT_NEAR(center_s.x, 1.0, 1e-9);
    ASSERT_NEAR(center_s.y, 1.0, 1e-9);
}

TEST(FigureTest, InvalidCreationThrowsException) {
    EXPECT_THROW(Triangle t({0,0}, {1,1}, {2,2}), exept::GeomFigueExcept);

    EXPECT_THROW(Rectangle r({0,0}, {1,1}, {2,1}, {1,0}), exept::GeomFigueExcept);
    
    EXPECT_THROW(Square s({0,0}, {1,1}, {3,1}, {2,0}), exept::GeomFigueExcept);
    
    EXPECT_THROW(Square s({0,0}, {3,0}, {3,2}, {0,2}), exept::GeomFigueExcept);
}

TEST(VectorTest, PushBackAndErase) {
    Vector v;
    ASSERT_EQ(v.Size(), 0);
    v.PushBack(new Square({0,0}, {1,0}, {1,1}, {0,1}));
    v.PushBack(new Triangle({0,0}, {2,0}, {1,2}));
    ASSERT_EQ(v.Size(), 2);

    v.Erase(0);
    ASSERT_EQ(v.Size(), 1);
    
    ASSERT_NEAR(static_cast<double>(*v[0]), 2.0, 1e-9);
}

TEST(VectorTest, MoveSemantics) {
    Vector v1;
    v1.PushBack(new Rectangle({0,0}, {1,0}, {1,1}, {0,1}));
    const Figure* original_ptr = v1[0];

    Vector v2 = std::move(v1);
    ASSERT_EQ(v1.Size(), 0);
    ASSERT_EQ(v2.Size(), 1);
    ASSERT_EQ(v2[0], original_ptr);

    Vector v3;
    v3.PushBack(new Triangle({0,0}, {1,0}, {0,1}));
    v3 = std::move(v2);
    ASSERT_EQ(v2.Size(), 0);
    ASSERT_EQ(v3.Size(), 1);
    ASSERT_EQ(v3[0], original_ptr);
}

TEST(VectorTest, OutOfRange) {
    Vector v;
    
    EXPECT_THROW(v.Erase(0), std::out_of_range);
    v.PushBack(new Square({0,0}, {0,1}, {1,1}, {1,0}));
    
    EXPECT_THROW(v[1], std::out_of_range);
    EXPECT_THROW(v.Erase(1), std::out_of_range);
}

TEST(GeometricEqualityTest, FiguresAreGeometricallyEqual) {
    Square s1({0,0}, {2,0}, {2,2}, {0,2});
    Square s2({5,5}, {7,5}, {7,7}, {5,7});
    EXPECT_TRUE(s1 == s2);

    Square s3({0,0}, {3,0}, {3,3}, {0,3});
    EXPECT_FALSE(s1 == s3);
    
    Rectangle r1({0,0}, {3,0}, {3,2}, {0,2});
    Rectangle r2({0,0}, {2,0}, {2,3}, {0,3});
    EXPECT_TRUE(r1 == r2);

    Rectangle r3({10,10}, {13,10}, {13,12}, {10,12});
    EXPECT_TRUE(r1 == r3);

    Rectangle r_as_sq({0,0}, {2,0}, {2,2}, {0,2});
    EXPECT_FALSE(s1 == r_as_sq);
    
    Triangle t1({0,0}, {3,0}, {0,4});
    Triangle t2({0,4}, {0,0}, {3,0});
    EXPECT_TRUE(t1 == t2);

    Triangle t3({5,5}, {8,5}, {5,9}); 
    EXPECT_TRUE(t1 == t3);
    
    Triangle t4({0,0}, {1,0}, {0,1});
    EXPECT_FALSE(t1 == t4);
}

TEST(VectorFunctionalityTest, CalculateTotalArea) {
    Vector figures;

    figures.PushBack(new Square({0,0}, {2,0}, {2,2}, {0,2}));
    figures.PushBack(new Rectangle({0,0}, {3,0}, {3,5}, {0,5}));
    figures.PushBack(new Triangle({0,0}, {4,0}, {0,3}));
    
    double expected_total_area = 4.0 + 15.0 + 6.0;

    double actual_total_area = 0.0;
    for (size_t i = 0; i < figures.Size(); ++i) {
        actual_total_area += static_cast<double>(*figures[i]);
    }
    ASSERT_NEAR(actual_total_area, expected_total_area, 1e-9);
}

TEST(VectorFunctionalityTest, TotalAreaOfEmptyVectorIsZero) {
    Vector figures;
    
    double total_area = 0.0;
    for (size_t i = 0; i < figures.Size(); ++i) {
        total_area += static_cast<double>(*figures[i]);
    }

    ASSERT_DOUBLE_EQ(total_area, 0.0);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}