# frozen_string_literal: true

require "rbconfig"

# The entry point: `require "libzip"`.
#
# A precompiled gem ships one extension per Ruby ABI under
# lib/libzip_ruby/<abi>/, <abi> being the major.minor of the interpreter it was
# built for (an extension built for 4.0 loads on any 4.0.x).  In a source
# checkout that directory does not exist and we fall through to $LOAD_PATH,
# which `zig build`/`script/package` point at zig-out/lib.
#
# Linux gems have a build for each OpenSSL version, in openssl4/ and openssl3/.
# We use the newest one that loads.
abi = RbConfig::CONFIG["ruby_version"][/\A\d+\.\d+/]
precompiled = File.expand_path("libzip_ruby/#{abi}", __dir__)
builds = %w[openssl4 openssl3].map { |name| File.join(precompiled, name) }.select { |dir| File.directory?(dir) }

if builds.empty?
  $LOAD_PATH.unshift(precompiled) if File.directory?(precompiled)
  require "libzip_ruby"
else
  loaded = builds.any? do |dir|
    $LOAD_PATH.unshift(dir)
    require "libzip_ruby"
    true
  rescue LoadError => e
    $LOAD_PATH.delete(dir)
    # Try the other build only if this OpenSSL is missing.
    raise unless e.message.include?("libcrypto")
  end
  raise LoadError, "libzip-ruby needs OpenSSL 3 or 4 (libcrypto.so.3 or libcrypto.so.4)" unless loaded
end

# Everything this gem defines lives under LibZip.  There is deliberately no
# top-level `Zip` constant: rubyzip owns that name, and defining a second, much
# smaller `Zip` would hijack any transitive `require "zip"` that resolves to us.
