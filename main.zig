const std = @import("std");
const print = std.debug.print;
const path = "/Users/kacper/Downloads";

const Tm = extern struct {
    sec: c_int,
    min: c_int,
    hour: c_int,
    mday: c_int,
    mon: c_int,
    year: c_int,
    wday: c_int,
    yday: c_int,
    isdst: c_int,
    gmtoff: c_long,
    zone: ?[*:0]const u8,
};

extern "c" fn localtime_r(t: *const c_long, out: *Tm) ?*Tm;
extern "c" fn strftime(buf: [*]u8, max: usize, fmt: [*:0]const u8, tm: *const Tm) usize;

fn formatTime(buf: []u8, ns: i96) ![]const u8 {
    const secs: c_long = @intCast(@divFloor(ns, std.time.ns_per_s));
    var tm: Tm = undefined;
    if (localtime_r(&secs, &tm) == null) return error.InvalidTime;
    return buf[0..strftime(buf.ptr, buf.len, "%d-%m-%Y %H:%M", &tm)];
}

pub fn main(init: std.process.Init) !void {
    const gpa = init.gpa;
    const io = init.io;
    var dir = try std.Io.Dir.cwd().openDir(io, path, .{ .access_sub_paths = true });
    defer dir.close(io);
    var file = try dir.createFile(io, ".removed", .{});
    defer file.close(io);

    var buf: [4096]u8 = undefined;
    var file_writer = file.writer(io, &buf);
    const w = &file_writer.interface;

    while (true) {
        const now_ns = std.Io.Clock.real.now(io).nanoseconds;

        var walker = try dir.walk(gpa);
        defer walker.deinit();

        while (try walker.next(io)) |entry| {
            if (entry.kind != .file) continue;
            if (!std.mem.endsWith(u8, entry.basename, ".dmg")) continue;

            const stat = try dir.statFile(io, entry.path, .{});
            const age_ns = now_ns - stat.mtime.nanoseconds;
            if (age_ns < 0) continue;
            if (age_ns > std.time.ns_per_hour * 24) {
                try dir.deleteFile(io, entry.path);
                var time_buf: [32]u8 = undefined;
                try w.print("{s} {s}\n", .{ try formatTime(&time_buf, now_ns), entry.basename });
                try w.flush();
                // print("{s}\n", .{entry.path});
            }
        }
        try std.Io.sleep(io, .fromSeconds(60 * 30), .awake);
    }
}
