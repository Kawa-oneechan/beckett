# Beckett Reference

## Utilities
TODO: Describe them here.

### Functions

#### `Screenshot()`
Takes a screenshot, saving as a timestamped PNG.

#### `float MoveTowards(float current, float target, float max)`
Moves a value towards a target.
#### `glm::vec2 MoveTowards(vec2 current, vec2 target, float max)`
Moves a point towards a target. Also available for `vec3`.
#### `float Angle(float current, float target)`
Returns the smallest difference between two angles.
#### `float Angle(vec2 from, vec2 to)`
Returns the smallest angle between two points. Also available for `vec3`.
#### `float MoveTowardsAngle(float current, float target, float max)`
Like `MoveTowards` but handles full circle wrapping.

## ShapeUtils

### Functions

#### `PointInPoly(vec2 point, polygon poly)`
Returns true if the specified point is inside the polygon.

#### `PointInRect(vec2 point, vec4 rect)`
Returns true if the specified point is inside the rectangle.

## JsonUtils

### Functions

#### `GetJSONVec2(const jsonValue& val)`
Given a JSON array with two numbers in it, returns a `vec2` with those numbers.

#### `GetJSONVec3(const jsonValue& val)`
Given a JSON array with three numbers in it, returns a `vec3` with those numbers.

#### `GetJSONVec4(const jsonValue& val)`
Given a JSON array with four numbers in it, returns a `vec4` with those numbers.

#### `GetJSONColor(const jsonValue& val)`
Converts `[R,G,B]`, `[R,G,B,A]`, `"#RRGGBB"` or `"#AARRGGBB"` to a `vec4`. Returns an alpha of -1, which is impossible, on error.

#### `GetJSONDate(const jsonValue& val)`
Given a JSON array with two numbers in it, returns a `vec2` with those numbers (e.g. `[ 26, 6 ]`). But given a string that parses as `"mmm dd"` or `"mmm/dd"`, parses that as a three-letter month name and day pair (e.g. `"jun 26"`) and returns those numbers. Either way, the first returned value is a day from 1 to 31 and the second a month from 1 to 12 (e.g. `[ 26, 6 ]`).

#### `GetJSONVec(const glm::vec2& vec, bool asInt = false)`
Returns a JSON array initialized from a `vec2`, optionally casting to `int`.

#### `GetJSONVec(const glm::vec3& vec, bool asInt = false)`
Returns a JSON array initialized from a `vec3`, optionally casting to `int`.

#### `GetJSONVec(const glm::vec4& vec, bool asInt = false)`
Returns a JSON array initialized from a `vec4`, optionally casting to `int`.

#### `GetJSONVal(const jsonValue& jsonVal, T default)`
For `T` being `int`, `float`, `std::string`, `glm::vec2`, `glm::vec3`, or `glm::vec4`, this returns *either* the given value, or if that value is null (indicating it doesn't exist), the default. Use `GetJSONBool` if you need true or false values on account of integer/boolean confusion on the compiler's part.

## ColorUtils

### Functions

#### `LinearSRGBtoOkLab(vec3 c)`
Converts a linear sRGB color value to OkLab color space.

#### `LinearSRGBtoOkLab(float r, float g, float b)`
The same, but takes individual components. Still returns a `vec3` though.

#### `OkLabToLinearSRGB(vec3 c)`
Converts an OkLab color to linear sRGB.

#### `OkLabToLinearSRGB(float l, float a, float b)`
The same, but takes individual compoments.

#### `RGBtoHSV(vec3 c)`
Converts an RGB color value to HSV color space.

#### `RGBtoHSV(float r, float g, float b)`
The same, but takes individual components.

#### `HSVtoRGB(vec3 hsv)`
Converts an HSV color to RGB.

#### `HSVtoRGB(float h, float s, float v)`
The same, but takes individual components.

#### `RGBtoHSL(vec3 c)`
Converts an RGB color value to HSL color space.

#### `RGBtoHSL(float r, float g, float b)`
The same, but takes individual components.

#### `HSLtoRGB(vec3 hsl)`
Converts an HSL color to RGB.

#### `HSLtoRGB(float h, float s, float l)`
The same, but takes individual components.

As a reminder: in HSV space, bright red (255, 0, 0) would be 0°, 100%, 100%. In HSL, it'd be 0°, 100%, 50%.

## CrcUtils

### Functions

#### `GetCRC(string text)`
Returns the CRC32 hash for the given text.

#### `GetCRC(char* buffer, size_t len)`
Returns the CRC32 hash for the given data.

#### `GetFNVHash1A(char *buffer, size_t len)`
Returns the FNV-1a hash for the given data.



