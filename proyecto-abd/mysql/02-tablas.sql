-- phpMyAdmin SQL Dump
-- version 5.2.0
-- https://www.phpmyadmin.net/
--
-- Servidor: 127.0.0.1
-- Tiempo de generación: 26-04-2023 a las 12:48:27
-- Versión del servidor: 10.4.24-MariaDB
-- Versión de PHP: 8.1.6

use the_wouuus;

DROP TABLE IF EXISTS `calificaciones`;
DROP TABLE IF EXISTS `clientes`;
DROP TABLE IF EXISTS `generos`;
DROP TABLE IF EXISTS `prestamo`;
DROP TABLE IF EXISTS `ventas`;
DROP TABLE IF EXISTS `vinilos`;

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Base de datos: `thee wouuus`
--

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `calificaciones`
--

CREATE TABLE IF NOT EXISTS `calificaciones` (
  `id_calificacion` int(11) NOT NULL,
  `id_cliente` int(11) NOT NULL,
  `id_vinilo` int(11) NOT NULL,
  `calificacion` int(11) NOT NULL,
  `calificacion_media` int(11) NOT NULL,
  `comentario` varchar(500) COLLATE ucs2_unicode_ci DEFAULT NULL,
  `fecha_calificacion` date NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=ucs2 COLLATE=ucs2_unicode_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `clientes`
--

CREATE TABLE IF NOT EXISTS `clientes` (
  `id_cliente` int(11) NOT NULL,
  `nombre` varchar(50) COLLATE ucs2_unicode_ci NOT NULL,
  `direccion` varchar(100) COLLATE ucs2_unicode_ci NOT NULL,
  `telefono` varchar(20) COLLATE ucs2_unicode_ci NOT NULL,
  `email` varchar(50) COLLATE ucs2_unicode_ci NOT NULL,
  `password` varchar(255) COLLATE ucs2_unicode_ci NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=ucs2 COLLATE=ucs2_unicode_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `generos`
--

CREATE TABLE IF NOT EXISTS `generos` (
  `id_genero` int(11) NOT NULL,
  `nombre_genero` varchar(100) COLLATE ucs2_unicode_ci NOT NULL,
  `descripcion_genero` varchar(200) COLLATE ucs2_unicode_ci NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=ucs2 COLLATE=ucs2_unicode_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `prestamo`
--

CREATE TABLE IF NOT EXISTS `prestamo` (
  `id` int(11) NOT NULL,
  `id_vinilo` int(11) NOT NULL,
  `id_cliente` int(11) NOT NULL,
  `fecha_inicio` date NOT NULL,
  `fecha_fin` date NOT NULL,
  `estado` enum('activo','terminado') COLLATE ucs2_unicode_ci NOT NULL DEFAULT 'activo'
) ENGINE=InnoDB DEFAULT CHARSET=ucs2 COLLATE=ucs2_unicode_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `ventas`
--

CREATE TABLE IF NOT EXISTS `ventas` (
  `id_venta` int(11) NOT NULL,
  `id_cliente` int(11) NOT NULL,
  `id_vinilo` int(11) NOT NULL,
  `fecha` date NOT NULL,
  `precio` decimal(10,2) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=ucs2 COLLATE=ucs2_unicode_ci;

-- --------------------------------------------------------

--
-- Estructura de tabla para la tabla `vinilos`
--

CREATE TABLE IF NOT EXISTS `vinilos` (
  `id_vinilo` int(11) NOT NULL,
  `titulo` varchar(100) COLLATE ucs2_unicode_ci NOT NULL,
  `artista` varchar(100) COLLATE ucs2_unicode_ci NOT NULL,
  `anio_lanzamiento` int(11) NOT NULL,
  `genero` varchar(50) COLLATE ucs2_unicode_ci NOT NULL,
  `id_genero` int(11) NOT NULL,
  `descripcion` text COLLATE ucs2_unicode_ci DEFAULT NULL,
  `valor` decimal(10,2) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=ucs2 COLLATE=ucs2_unicode_ci;


/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;