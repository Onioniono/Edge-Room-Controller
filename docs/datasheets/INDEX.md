# Datasheets

Original manufacturer documentation for project hardware. 

Use applicable local documents as the primary source. Access external sources only when the required information is unavailable, insufficient, or inapplicable within the local documentation.

## Documentation

| Component          | Local filename           | Official source                                                                                                                       |
| ------------------ | ------------------------ | ------------------------------------------------------------------------------------------------------------------------------------- |
| ESP32-S3           | `ESP32-S3.pdf`           | [Chip datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)                               |
| ESP32-S3-WROOM-1   | `ESP32-S3-WROOM-1.pdf`   | [Module datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf)            |
| ESP32-S3           | `ESP32-S3-TRM.pdf`       | [Technical reference manual](https://www.espressif.com/sites/default/files/documentation/esp32-s3_technical_reference_manual_en.pdf)  |
| ESP32-S3-DevKitC-1 | `ESP32-S3-DevKitC-1.pdf` | [Development board user guide](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide.html) |
| BME280             | `BME280.pdf`             | [Datasheet](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bme280-ds002.pdf)                           |
| INMP441            | `INMP441.pdf`            | [Datasheet](https://invensense.tdk.com/wp-content/uploads/2015/02/INMP441.pdf)                                                        |
| WS2812E            | `WS2812E.pdf`            | [Manufacturer product page](https://www.world-semi.com/products/ws2812e.html)                                                         |
| SN74AHCT125N       | `SN74AHCT125.pdf`        | [Datasheet](https://www.ti.com/lit/ds/symlink/sn74ahct125.pdf)                                                                        |
| PEC11R             | `PEC11R.pdf`             | [Datasheet](https://www.bourns.com/docs/Product-Datasheets/PEC11R.pdf)                                                                |

### Addendum

Listed local filenames do not establish that documents have been downloaded.

The PEC11R-4215F-S0024 encoder has been ordered; receipt and physical verification are pending. Hosyond display-board documentation applicability is unresolved; do not treat candidate Elecrow/LCDWIKI/VIEWE specifications as verified for this board.

The exact WS2812E revision is unverified. Available datasheets contain model-label inconsistencies or describe related components. Do NOT alter the hardware-tested LED timing configuration solely to conform to these documents.

## Restrictions

- Only this INDEX.md is Git-tracked.
- Manufacturer documents are local-only and read-only to agents.
- Do not download, create, modify, rename, or remove documents.
- Verify document revision and applicability before use.
- Cite the original source and relevant page, table, or section.
- Record reusable technical facts according to the reference policy.
- Do not directly link ignored files from Git-tracked documentation.
- Modifications to this index require owner authorization.

## Related documentation

- [Hardware overview](../hardware/INDEX.md)
- [Component inventory](../hardware/component-inventory.md)
- [Pin map](../hardware/pin-map.md)
- [Technical references](../references/INDEX.md)
- [Documentation index](../INDEX.md)