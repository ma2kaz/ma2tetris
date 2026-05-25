<<<<<<< HEAD
/*!
 *  @file       fixed.h
 *  @brief      固定小数点数を表すクラスの定義
 *
 */


// #pragma once
#ifndef FIXED_H
#define FIXED_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdint.h>

#if 0
#include <gba_types.h>
#endif


/*!
 *  @class      Fixed
 *  @brief      固定小数点数を表すクラス
 *  @note       固定小数点数は、
 *               - 整数部と小数部を分けて管理する方法
 *               - 1つの整数型で管理する方法
 *              など、様々な実装方法がある
 *
 */
class Fixed
{
public:
    //! 小数点以下の桁数を表す定数
    static const int SCALE = 10000;

    //! コンストラクタ
    Fixed( int16_t integerPart = 0, uint16_t decimalPart = 0 )
    {
        nInt = integerPart;
        nDec = decimalPart;
    }

    //! 加算
    Fixed operator+( const Fixed& other ) const
    {
        int16_t newInt = nInt + other.nInt;
        uint16_t newDec = nDec + other.nDec;

        //! 小数繰り上がり
        if( newDec >= SCALE ){
            newInt += newDec / SCALE;
            newDec %= SCALE;
        }
        return Fixed( newInt, newDec );
    }

    //! +=
    Fixed& operator+=( const Fixed& other )
    {
        *this = *this + other;
        return *this;
    }

    //! 整数部分取得
    int16_t GetInteger( void ) const
    {
        return nInt;
    }

    //! 小数部分取得
    uint16_t GetDecimal( void ) const
    {
        return nDec;
    }

    //! クリア(整数部分と小数部分を両方とも0にする)
    void Clear( void )
    {
        nInt = 0;
        nDec = 0;
    }

    //! 整数部分クリア
    int16_t ClearInteger( void )
    {
        nInt = 0;
		return nInt;
    }

    //! 小数部分クリア
    uint16_t ClearDecimal( void )
    {
        nDec = 0;
		return nDec;
    }

    //! デバッグ表示
    void Print( void ) const
    {
        printf( "%d.%04d\n", nInt, nDec );
    }

private:
    int16_t nInt;   // 整数部分
    uint16_t nDec;   // 小数部分

};



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! FIXED_H
=======
/*!
 *  @file       fixed.h
 *  @brief      固定小数点数を表すクラスの定義
 *
 */


// #pragma once
#ifndef FIXED_H
#define FIXED_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdint.h>

#if 0
#include <gba_types.h>
#endif


/*!
 *  @class      Fixed
 *  @brief      固定小数点数を表すクラス
 *  @note       固定小数点数は、
 *               - 整数部と小数部を分けて管理する方法
 *               - 1つの整数型で管理する方法
 *              など、様々な実装方法がある
 *
 */
class Fixed
{
public:
    //! 小数点以下の桁数を表す定数
    static const int SCALE = 10000;

    //! コンストラクタ
    Fixed( int16_t integerPart = 0, uint16_t decimalPart = 0 )
    {
        nInt = integerPart;
        nDec = decimalPart;
    }

    //! 加算
    Fixed operator+( const Fixed& other ) const
    {
        int16_t newInt = nInt + other.nInt;
        uint16_t newDec = nDec + other.nDec;

        //! 小数繰り上がり
        if( newDec >= SCALE ){
            newInt += newDec / SCALE;
            newDec %= SCALE;
        }
        return Fixed( newInt, newDec );
    }

    //! +=
    Fixed& operator+=( const Fixed& other )
    {
        *this = *this + other;
        return *this;
    }

    //! 整数部分取得
    int16_t GetInteger( void ) const
    {
        return nInt;
    }

    //! 小数部分取得
    uint16_t GetDecimal( void ) const
    {
        return nDec;
    }

    //! クリア(整数部分と小数部分を両方とも0にする)
    void Clear( void )
    {
        nInt = 0;
        nDec = 0;
    }

    //! 整数部分クリア
    int16_t ClearInteger( void )
    {
        nInt = 0;
		return nInt;
    }

    //! 小数部分クリア
    uint16_t ClearDecimal( void )
    {
        nDec = 0;
		return nDec;
    }

    //! デバッグ表示
    void Print( void ) const
    {
        printf( "%d.%04d\n", nInt, nDec );
    }

private:
    int16_t nInt;   // 整数部分
    uint16_t nDec;   // 小数部分

};



#ifdef __cplusplus
};
#endif //! __cplusplus
#endif //! FIXED_H
>>>>>>> 7a597f67b01faba60b5b546452ab24bfdb597044
