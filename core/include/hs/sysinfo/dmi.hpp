#pragma once

#include <optional>
#include <string_view>
#include <string>
#include <algorithm>
#include <cctype>
#include <hs/detail/string_utils.hpp>

namespace hs::sysinfo
{
	/// Oczyszcza wartość odczytaną z pliku DMI (/sys/class/dmi/id/*).
	///
	/// Producenci płyt i urządzeń często zostawiają w BIOS-ie tekst domyślny
	/// zamiast prawdziwej nazwy (np. "Default string", "To Be Filled By O.E.M.").
	/// Taka wartość nie niesie żadnej informacji, więc traktujemy ją jak brak danych.
	///
	/// @param text surowa zawartość pliku (zwykle z końcowym '\n')
	/// @return tekst bez białych znaków na krańcach, z zachowaną oryginalną
	///         wielkością liter; std::nullopt, gdy tekst jest pusty lub jest
	///         jedną ze znanych wartości-śmieci (porównanie bez względu na wielkość liter)
	inline std::optional<std::string> clean_dmi_value(std::string_view text)
	{
		const auto trimmed = detail::trim(text);

		if (trimmed.empty()) return std::nullopt;

		std::string lower(trimmed);

		std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c)
		{
			return static_cast<char>(std::tolower(c));
		});

		for (const std::string_view trash : {"default string", "to be filled by o.e.m.", "system product name",
			"system manufacturer", "system version", "not specified", "none", "n/a"})
		{
			if (lower == trash) return std::nullopt;
		}

		return std::string(trimmed); // chyba nie trzbea przekazywać trimmed.begin i end?
	}

	/// Mówi, czy dla danego typu obudowy pokazujemy "model urządzenia".
	///
	/// Dla laptopów i komputerów all-in-one nazwa handlowa urządzenia jest
	/// informacją, o którą użytkownik pyta (np. "ThinkPad X1 Carbon"). Na
	/// pecetach składanych samodzielnie pola DMI opisują w praktyce płytę
	/// główną albo zawierają śmieci, więc tam modelu urządzenia nie pokazujemy.
	///
	/// @param chassis_type liczba z pliku /sys/class/dmi/id/chassis_type
	///        (kody z tabeli typów obudów w specyfikacji SMBIOS)
	/// @return true dla: 8 (Portable), 9 (Laptop), 10 (Notebook),
	///         13 (All in One), 14 (Sub Notebook), 31 (Convertible),
	///         32 (Detachable); false dla wszystkich pozostałych,
	///         także nieznanych i ujemnych
	inline bool has_device_model_chassis(int chassis_type)
	{
		switch(chassis_type)
		{
			case 8: case 9: case 10: case 13: case 14: case 31: case 32: return true;
			default: return false;
		}
	}
}