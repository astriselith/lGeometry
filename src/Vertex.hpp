#pragma once

#include "Vector2.hpp"
#include "Vector3.hpp"

#include <type_traits>

template <typename T>
class Vertex
{
    static_assert(std::is_arithmetic_v<T>, "Vertex<T> requires an arithmetic type");
public:
    Vector3<T> position;
    Vector3<T> normal;
    Vector2<T> uv;
    Vector3<T> color;

    Vertex() = default;
    Vertex(const Vector3<T>& position_, const Vector3<T>& normal_,
           const Vector2<T>& uv_, const Vector3<T>& color_);

    static void _sum(const Vertex<T>& a, const Vertex<T>& b, Vertex<T>& out);
    static void _sub(const Vertex<T>& a, const Vertex<T>& b, Vertex<T>& out);
    static void _mul(const Vertex<T>& a, T s, Vertex<T>& out);
    static void _div(const Vertex<T>& a, T s, Vertex<T>& out);
    static void _neg(const Vertex<T>& a, Vertex<T>& out);
    static void _lerp(const Vertex<T>& a, const Vertex<T>& b, T t, Vertex<T>& out);
    static void _min(const Vertex<T>& a, const Vertex<T>& b, Vertex<T>& out);
    static void _max(const Vertex<T>& a, const Vertex<T>& b, Vertex<T>& out);

    static void _dot(const Vertex<T>& a, const Vertex<T>& b, T& out);
    static void _lengthSquared(const Vertex<T>& v, T& out);
    static void _length(const Vertex<T>& v, T& out);
    static void _distanceSquared(const Vertex<T>& a, const Vertex<T>& b, T& out);
    static void _distance(const Vertex<T>& a, const Vertex<T>& b, T& out);

    static Vertex<T> sum(const Vertex<T>& a, const Vertex<T>& b);
    static Vertex<T> sub(const Vertex<T>& a, const Vertex<T>& b);
    static Vertex<T> mul(const Vertex<T>& a, T s);
    static Vertex<T> div(const Vertex<T>& a, T s);
    static Vertex<T> neg(const Vertex<T>& a);
    static Vertex<T> lerp(const Vertex<T>& a, const Vertex<T>& b, T t);
    static Vertex<T> min(const Vertex<T>& a, const Vertex<T>& b);
    static Vertex<T> max(const Vertex<T>& a, const Vertex<T>& b);

    static T dot(const Vertex<T>& a, const Vertex<T>& b);
    static T lengthSquared(const Vertex<T>& v);
    static T length(const Vertex<T>& v);
    static T distanceSquared(const Vertex<T>& a, const Vertex<T>& b);
    static T distance(const Vertex<T>& a, const Vertex<T>& b);

    static Vertex<T> zero();
    static Vertex<T> one();

    Vertex<T> sum(const Vertex<T>& o) const;
    Vertex<T> sub(const Vertex<T>& o) const;
    Vertex<T> mul(T s) const;
    Vertex<T> div(T s) const;
    Vertex<T> neg() const;
    Vertex<T> lerp(const Vertex<T>& o, T t) const;
    Vertex<T> min(const Vertex<T>& o) const;
    Vertex<T> max(const Vertex<T>& o) const;

    T dot(const Vertex<T>& o) const;
    T lengthSquared() const;
    T length() const;
    T distanceSquared(const Vertex<T>& o) const;
    T distance(const Vertex<T>& o) const;

    Vertex<T> operator+(const Vertex<T>& o) const;
    Vertex<T> operator-(const Vertex<T>& o) const;
    Vertex<T> operator*(T s) const;
    Vertex<T> operator/(T s) const;
    Vertex<T> operator-() const;

    Vertex<T>& operator+=(const Vertex<T>& o);
    Vertex<T>& operator-=(const Vertex<T>& o);
    Vertex<T>& operator*=(T s);
    Vertex<T>& operator/=(T s);

    bool operator==(const Vertex<T>& o) const;
    bool operator!=(const Vertex<T>& o) const;
};

using VertexF = Vertex<float>;
using VertexD = Vertex<double>;

#include "Vertex.tpp"
