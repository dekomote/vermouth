.pragma library

// Format a play time given in seconds as "H:MM:SS". Returns an empty string
// when there is nothing to show (zero or invalid input).
function formatPlayTime(seconds) {
    if (!seconds || seconds <= 0)
        return "";
    seconds = Math.floor(seconds);
    var h = Math.floor(seconds / 3600);
    var m = Math.floor((seconds % 3600) / 60);
    var s = seconds % 60;
    function pad(n) {
        return n < 10 ? "0" + n : "" + n;
    }
    return h + ":" + pad(m) + ":" + pad(s);
}

// True for a usable date (plain JS Dates lack isValid()).
function isValidDateTime(date) {
    if (!date)
        return false;
    var t = date.getTime ? date.getTime() : NaN;
    return !isNaN(t) && t >= 0;
}

// Elapsed units relative to now: { bucket, count, years, months } or null.
// Localize in QML — JS files can't call i18n().
function relativeTimeParts(date) {
    if (!isValidDateTime(date))
        return null;
    var diff = Math.floor((new Date().getTime() - date.getTime()) / 1000);
    if (isNaN(diff) || diff < 0)
        return null;

    var MIN = 60, HOUR = 60 * MIN, DAY = 24 * HOUR;

    if (diff < MIN)
        return { bucket: "now", count: 0, years: 0, months: 0 };
    if (diff < HOUR)
        return { bucket: "min", count: Math.floor(diff / MIN), years: 0, months: 0 };
    if (diff < DAY)
        return { bucket: "hour", count: Math.floor(diff / HOUR), years: 0, months: 0 };
    if (diff < 30 * DAY)
        return { bucket: "day", count: Math.floor(diff / DAY), years: 0, months: 0 };

    // Calendar years and months from here on.
    var now = new Date();
    var years = now.getFullYear() - date.getFullYear();
    var months = now.getMonth() - date.getMonth();
    if (months < 0) {
        years--;
        months += 12;
    }
    // Don't count a month that hasn't elapsed in full (e.g. Jan 31 -> Mar 1).
    if (years > 0 && now.getDate() < date.getDate()) {
        months--;
        if (months < 0) {
            years--;
            months += 12;
        }
    }
    if (years > 0)
        return { bucket: "year", count: years, years: years, months: months };
    if (months > 0)
        return { bucket: "month", count: months, years: 0, months: months };
    return null;
}

// Parse a play time in "H:MM:SS", "M:SS" or plain-seconds form into seconds.
// Returns 0 for an empty string, or NaN for invalid input.
function parsePlayTime(text) {
    var t = (text || "").trim();
    if (t === "")
        return 0;
    var parts = t.split(":");
    if (parts.length > 3)
        return NaN;
    var total = 0;
    for (var i = 0; i < parts.length; i++) {
        var n = parseInt(parts[i], 10);
        if (isNaN(n) || n < 0)
            return NaN;
        if (i === parts.length - 1)
            total += n; // seconds
        else if (i === parts.length - 2)
            total += n * 60; // minutes
        else
            total += n * 3600; // hours
    }
    return total;
}
